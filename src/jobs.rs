//! Convert -> upload BIN -> upload MP3 -> confirm the name shows up in the fan's list. One job at a time.
use crate::device::upload_file;
use crate::encode::{convert, Circle, ColourMode};
use std::net::SocketAddr;
use std::path::PathBuf;
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::mpsc::{self, Sender};
use std::sync::{Arc, Mutex};
use std::thread;
use std::time::{Duration, Instant};

const MAX_NAME: usize = 30;
const CONFIRM_TIMEOUT: Duration = Duration::from_secs(15);

/// Upper-case, fold Latin accents, other runs -> `_`, trim `_`, max 30 chars, never empty.
pub fn sanitize_name(stem: &str) -> String {
    let mut s = String::new();
    for c in stem.to_uppercase().chars() {
        let c = match c {
            'Á' | 'À' | 'Â' | 'Ã' | 'Ä' => 'A',
            'É' | 'È' | 'Ê' | 'Ë' => 'E',
            'Í' | 'Ì' | 'Î' | 'Ï' => 'I',
            'Ó' | 'Ò' | 'Ô' | 'Õ' | 'Ö' => 'O',
            'Ú' | 'Ù' | 'Û' | 'Ü' => 'U',
            'Ç' => 'C',
            'Ñ' => 'N',
            c => c,
        };
        if c.is_ascii_uppercase() || c.is_ascii_digit() || c == '-' || c == '_' {
            s.push(c);
        } else if !s.ends_with('_') {
            s.push('_');
        }
    }
    s.truncate(MAX_NAME);
    let s = s.trim_matches('_');
    if s.is_empty() { "VIDEO".into() } else { s.into() }
}

/// `base`, else `base_2`, `base_3`... (base shortened so the result stays <= 30 chars).
pub fn unique_name(base: &str, taken: &[String]) -> String {
    if !taken.iter().any(|t| t == base) {
        return base.to_string();
    }
    (2..)
        .map(|n| {
            let suf = format!("_{n}");
            let keep: String = base.chars().take(MAX_NAME - suf.len()).collect();
            keep + &suf
        })
        .find(|c| !taken.contains(c))
        .unwrap()
}

#[derive(Clone, Debug)]
pub struct Job {
    pub id: u64,
    pub src: PathBuf,
    pub name: String,
    pub circle: Circle,
    pub mode: ColourMode,
}

#[derive(Clone, Debug, PartialEq)]
pub enum JobState {
    Queued,
    Converting(f32),
    /// Name actually used on the fan (sent once, before `Uploading`, only if it differs from the sanitized request).
    Renamed(String),
    Uploading(f32),
    Confirming,
    Done,
    Failed(String),
    Cancelled,
}

type Flags = Arc<Mutex<Vec<(u64, Arc<AtomicBool>)>>>;

pub struct Queue {
    tx: Sender<(Job, Arc<AtomicBool>)>,
    flags: Flags,
    events: Sender<(u64, JobState)>,
}

impl Queue {
    pub fn start(addr: SocketAddr, fan_list: Arc<Mutex<Vec<String>>>, events: Sender<(u64, JobState)>) -> Queue {
        Self::start_with_timeout(addr, fan_list, events, CONFIRM_TIMEOUT)
    }

    pub fn start_with_timeout(
        addr: SocketAddr,
        fan_list: Arc<Mutex<Vec<String>>>,
        events: Sender<(u64, JobState)>,
        confirm_timeout: Duration,
    ) -> Queue {
        let (tx, rx) = mpsc::channel::<(Job, Arc<AtomicBool>)>();
        let flags: Flags = Default::default();
        let (flags2, ev) = (flags.clone(), events.clone());
        thread::spawn(move || {
            for (job, cancel) in rx {
                let end = run(&job, &cancel, addr, &fan_list, &ev, confirm_timeout);
                ev.send((job.id, end)).ok();
                flags2.lock().unwrap().retain(|(id, _)| *id != job.id);
            }
        });
        Queue { tx, flags, events }
    }

    pub fn push(&self, job: Job) {
        let flag = Arc::new(AtomicBool::new(false));
        self.flags.lock().unwrap().push((job.id, flag.clone()));
        self.events.send((job.id, JobState::Queued)).ok();
        self.tx.send((job, flag)).ok();
    }

    /// Queued/converting: cancels. Uploading: only honoured before the BIN data starts.
    pub fn cancel(&self, id: u64) {
        if let Some((_, f)) = self.flags.lock().unwrap().iter().find(|(i, _)| *i == id) {
            f.store(true, Ordering::Relaxed);
        }
    }
}

/// Runs one job; returns the final state. Temp dir is always removed.
fn run(job: &Job, cancel: &AtomicBool, addr: SocketAddr, list: &Mutex<Vec<String>>, ev: &Sender<(u64, JobState)>, timeout: Duration) -> JobState {
    let dir = std::env::temp_dir().join("holofan").join(job.id.to_string());
    let r = run_in(job, cancel, addr, list, ev, timeout, &dir);
    let _ = std::fs::remove_dir_all(&dir);
    r
}

fn run_in(job: &Job, cancel: &AtomicBool, addr: SocketAddr, list: &Mutex<Vec<String>>, ev: &Sender<(u64, JobState)>, timeout: Duration, dir: &std::path::Path) -> JobState {
    let id = job.id;
    let emit = |s| ev.send((id, s)).ok();
    if cancel.load(Ordering::Relaxed) {
        return JobState::Cancelled;
    }
    if let Err(e) = std::fs::create_dir_all(dir) {
        return JobState::Failed(format!("{}: {e}", dir.display()));
    }
    let (bin, mp3) = (dir.join("out.BIN"), dir.join("out.mp3"));
    if let Err(e) = convert(&job.src, job.circle, job.mode, &bin, Some(&mp3), &|f| { emit(JobState::Converting(f)); }, cancel) {
        return if e == "Cancelled" { JobState::Cancelled } else { JobState::Failed(e) };
    }
    let want = sanitize_name(&job.name);
    let name = unique_name(&want, &list.lock().unwrap());
    if name != want {
        emit(JobState::Renamed(name.clone()));
    }
    let files: Vec<(String, PathBuf)> = [(format!("{name}.BIN"), bin), (format!("{name}.mp3"), mp3)]
        .into_iter()
        .filter(|(_, p)| p.is_file())
        .collect();
    let total: u64 = files.iter().filter_map(|(_, p)| std::fs::metadata(p).ok()).map(|m| m.len()).sum::<u64>().max(1);
    let mut done = 0u64;
    // Cancel only applies to the BIN (before its data starts); once the fan has a BIN, finish the MP3.
    let never = AtomicBool::new(false);
    for (i, (up_name, path)) in files.iter().enumerate() {
        let r = upload_file(addr, up_name, path, &|s, _| { emit(JobState::Uploading(((done + s) as f64 / total as f64) as f32)); }, if i == 0 { cancel } else { &never });
        match r {
            Ok(()) => done += std::fs::metadata(path).map(|m| m.len()).unwrap_or(0),
            Err(crate::device::UploadError::Cancelled) if i == 0 => return JobState::Cancelled,
            Err(e) => return JobState::Failed(e.to_string()),
        }
    }
    emit(JobState::Confirming);
    let end = Instant::now() + timeout;
    loop {
        if list.lock().unwrap().iter().any(|n| *n == name) {
            return JobState::Done;
        }
        if Instant::now() >= end {
            return JobState::Failed("Upload not confirmed by the fan".into());
        }
        thread::sleep(Duration::from_millis(100));
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn sanitize_name_cases() {
        assert_eq!(sanitize_name("Ação final 2024 (versão longa)"), "ACAO_FINAL_2024_VERSAO_LONGA");
        assert_eq!(sanitize_name(&"x".repeat(40)), "X".repeat(30));
        assert_eq!(sanitize_name(&format!("{} y", "a".repeat(29))), "A".repeat(29)); // cut leaves trailing _ -> trimmed
        assert_eq!(sanitize_name("..."), "VIDEO");
        assert_eq!(sanitize_name("b-logo_1"), "B-LOGO_1");
    }

    #[test]
    fn unique_name_appends() {
        let t = |v: &[&str]| v.iter().map(|s| s.to_string()).collect::<Vec<_>>();
        assert_eq!(unique_name("JOAO", &t(&["JOAO", "JOAO_2"])), "JOAO_3");
        assert_eq!(unique_name("JOAO", &t(&["joao"])), "JOAO");
        assert_eq!(unique_name("JOAO", &[]), "JOAO");
        let long = "A".repeat(30);
        let u = unique_name(&long, &[long.clone()]);
        assert_eq!(u, format!("{}_2", "A".repeat(28)));
    }
}
