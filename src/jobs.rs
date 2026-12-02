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

// The fan keeps FAT 8.3 names: 8 characters.
const MAX_NAME: usize = 8;
const CONFIRM_TIMEOUT: Duration = Duration::from_secs(15);

/// Upper-case, fold Latin accents, other runs -> `_`, trim `_`, max 8 chars, never empty.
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

/// `base` (case-insensitive collision), else `base_2`, `base_3`... (base shortened so the result stays <= 8 chars).
pub fn unique_name(base: &str, taken: &[String]) -> String {
    // FAT SD card: names collide case-insensitively.
    if !taken.iter().any(|t| t.eq_ignore_ascii_case(base)) {
        return base.to_string();
    }
    (2..)
        .map(|n| {
            let suf = format!("_{n}");
            let keep: String = base.chars().take(MAX_NAME - suf.len()).collect();
            keep + &suf
        })
        .find(|c| !taken.iter().any(|t| t.eq_ignore_ascii_case(c)))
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

pub type Refresh = Arc<dyn Fn() + Send + Sync>;
type Flags = Arc<Mutex<Vec<(u64, Arc<AtomicBool>)>>>;

pub struct Queue {
    tx: Sender<(Job, Arc<AtomicBool>)>,
    flags: Flags,
    events: Sender<(u64, JobState)>,
}

impl Queue {
    pub fn start(addr: SocketAddr, fan_list: Arc<Mutex<Vec<String>>>, events: Sender<(u64, JobState)>, refresh: Refresh) -> Queue {
        Self::start_with_timeout(addr, fan_list, events, refresh, CONFIRM_TIMEOUT)
    }

    pub fn start_with_timeout(
        addr: SocketAddr,
        fan_list: Arc<Mutex<Vec<String>>>,
        events: Sender<(u64, JobState)>,
        refresh: Refresh,
        confirm_timeout: Duration,
    ) -> Queue {
        let (tx, rx) = mpsc::channel::<(Job, Arc<AtomicBool>)>();
        let flags: Flags = Default::default();
        let (flags2, ev) = (flags.clone(), events.clone());
        thread::spawn(move || {
            for (job, cancel) in rx {
                let end = run(&job, &cancel, addr, &fan_list, &ev, &refresh, confirm_timeout);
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
        if let Err(e) = self.tx.send((job, flag)) {
            self.events.send((e.0 .0.id, JobState::Failed("internal error".into()))).ok();
        }
    }

    /// Queued/converting: cancels. Uploading: only honoured before the BIN data starts.
    pub fn cancel(&self, id: u64) {
        if let Some((_, f)) = self.flags.lock().unwrap().iter().find(|(i, _)| *i == id) {
            f.store(true, Ordering::Relaxed);
        }
    }
}

/// Runs one job; returns the final state. Temp dir is always removed.
fn run(job: &Job, cancel: &AtomicBool, addr: SocketAddr, list: &Mutex<Vec<String>>, ev: &Sender<(u64, JobState)>, refresh: &Refresh, timeout: Duration) -> JobState {
    let dir = std::env::temp_dir().join("holofan").join(job.id.to_string());
    let r = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| run_in(job, cancel, addr, list, ev, refresh, timeout, &dir)))
        .unwrap_or_else(|_| JobState::Failed("internal error".into()));
    let _ = std::fs::remove_dir_all(&dir);
    r
}

fn run_in(job: &Job, cancel: &AtomicBool, addr: SocketAddr, list: &Mutex<Vec<String>>, ev: &Sender<(u64, JobState)>, refresh: &Refresh, timeout: Duration, dir: &std::path::Path) -> JobState {
    let id = job.id;
    let emit = |s| ev.send((id, s)).ok();
    if cancel.load(Ordering::Relaxed) {
        return JobState::Cancelled;
    }
    let _ = std::fs::remove_dir_all(dir); // stale leftovers from a crashed run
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
    // The fan sends its list only after a (re)connect hello, so ask for a fresh one every 2 s.
    refresh();
    let mut next = Instant::now() + Duration::from_secs(2);
    loop {
        if list.lock().unwrap().iter().any(|n| n.eq_ignore_ascii_case(&name)) {
            return JobState::Done;
        }
        if Instant::now() >= end {
            return JobState::Failed("Upload not confirmed by the fan".into());
        }
        if Instant::now() >= next {
            refresh();
            next += Duration::from_secs(2);
        }
        thread::sleep(Duration::from_millis(100));
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn sanitize_name_cases() {
        assert_eq!(sanitize_name("Ação final 2024 (versão longa)"), "ACAO_FIN");
        assert_eq!(sanitize_name(&"x".repeat(40)), "X".repeat(8));
        assert_eq!(sanitize_name(&format!("{} y", "a".repeat(7))), "A".repeat(7)); // cut leaves trailing _ -> trimmed
        assert_eq!(sanitize_name("..."), "VIDEO");
        assert_eq!(sanitize_name("b-logo_1"), "B-LOGO_1");
    }

    #[test]
    fn unique_name_appends() {
        let t = |v: &[&str]| v.iter().map(|s| s.to_string()).collect::<Vec<_>>();
        assert_eq!(unique_name("JOAO", &t(&["JOAO", "JOAO_2"])), "JOAO_3");
        assert_eq!(unique_name("JOAO", &t(&["joao"])), "JOAO_2");
        assert_eq!(unique_name("JOAO", &[]), "JOAO");
        let long = "ABCDEFGH".to_string();
        assert_eq!(unique_name(&long, &[long.clone()]), "ABCDEF_2");
        let taken: Vec<String> = std::iter::once(long.clone()).chain((2..10).map(|n| format!("ABCDEF_{n}"))).collect();
        assert_eq!(unique_name(&long, &taken), "ABCDE_10");
    }
}
