//! Live mapping tool for the owner's fan. Safe by construction:
//!   live                       print list + raw status
//!   live cmd <e c d g h m l a p q>   send one allowed playback/display command, print before/after
//!   live upload <file> <NAME>  convert+upload via the real Queue (NAME must start with HOLOFAN_)
//!   live A|B <NAME>            send A/B for NAME's freshly-read index (NAME must start with HOLOFAN_)
use holofan::device::{Device, DeviceEvent};
use holofan::encode::{Circle, ColourMode};
use holofan::jobs::{Job, JobState, Queue};
use holofan::proto::{Command, Status};
use std::sync::mpsc::{self, Receiver};
use std::sync::{Arc, Mutex};
use std::time::{Duration, Instant};

type Snap = (Vec<String>, Status);

fn fresh(d: &Device, rx: &Receiver<DeviceEvent>) -> Snap {
    while rx.try_recv().is_ok() {}
    let end = Instant::now() + Duration::from_secs(20);
    let mut next = Instant::now();
    while Instant::now() < end {
        if Instant::now() >= next {
            d.refresh();
            next = Instant::now() + Duration::from_secs(3);
        }
        if let Ok(DeviceEvent::List { names, status }) = rx.recv_timeout(Duration::from_millis(200)) {
            return (names, status);
        }
    }
    panic!("no list from fan");
}

fn show(tag: &str, s: &Snap) {
    let hex: Vec<String> = s.1.raw.iter().map(|b| format!("{b:02x}")).collect();
    println!("[{tag}] list={:?}\n[{tag}] raw={}", s.0, hex.join(" "));
}

/// The fan keeps only 8 chars of the name (FAT 8.3): match that exactly.
fn idx(s: &Snap, name: &str) -> usize {
    let short: String = name.chars().take(8).collect();
    s.0.iter().position(|n| *n == short).unwrap_or_else(|| panic!("{name} not in list: abort"))
}

fn main() {
    let a: Vec<String> = std::env::args().skip(1).collect();
    std::env::set_var("HOLOFAN_FFMPEG", "D:/3d screen/Windows App V13.0/ffmpeg.exe");
    let addr = "192.168.4.1:20320".parse().unwrap();
    let (tx, rx) = mpsc::channel();
    let d = Device::start(addr, tx);
    let before = fresh(&d, &rx);
    show("before", &before);
    let ts = || std::time::SystemTime::now().duration_since(std::time::UNIX_EPOCH).unwrap().as_secs();
    match a.iter().map(String::as_str).collect::<Vec<_>>().as_slice() {
        [] => {}
        ["cmd", c] => {
            let cmd = match *c {
                "e" => Command::PlayPause, "c" => Command::Next, "d" => Command::Prev,
                "g" => Command::SingleLoop, "h" => Command::ListLoop,
                "m" => Command::BrightUp, "l" => Command::BrightDown,
                "a" => Command::Power, "p" => Command::RotateCw, "q" => Command::RotateCcw,
                _ => panic!("command not allowed"),
            };
            println!("SEND {c} at epoch {}", ts());
            d.send(cmd).unwrap();
            std::thread::sleep(Duration::from_millis(1500));
            show("after", &fresh(&d, &rx));
        }
        [l @ ("A" | "B"), name] if name.starts_with("HOLOFAN_") => {
            let i = idx(&before, name) as u8; // 0-based: status byte 0 is a list row index in the vendor UI
            println!("SEND {l} idx={i} ({name}) at epoch {}", ts());
            d.send(if *l == "A" { Command::VideoA(i) } else { Command::VideoB(i) }).unwrap();
            std::thread::sleep(Duration::from_millis(2500));
            show("after", &fresh(&d, &rx));
        }
        ["upload", file, name] if name.starts_with("HOLOFAN_") => {
            let list = Arc::new(Mutex::new(before.0.clone()));
            let (jtx, jrx) = mpsc::channel();
            let d = Arc::new(d);
            let d2 = d.clone();
            let q = Queue::start(addr, list.clone(), jtx, Arc::new(move || d2.refresh()));
            let t0 = Instant::now();
            println!("UPLOAD {name} start epoch {}", ts());
            q.push(Job { id: 1, src: file.into(), name: name.to_string(), circle: Circle { cx: 320.0, cy: 240.0, r: 240.0 }, mode: ColourMode::Common });
            loop {
                while let Ok(e) = rx.try_recv() {
                    if let DeviceEvent::List { names, .. } = e { *list.lock().unwrap() = names; }
                }
                if let Ok((_, s)) = jrx.recv_timeout(Duration::from_millis(100)) {
                    if !matches!(s, JobState::Converting(_) | JobState::Uploading(_)) { println!("{s:?} t={:.1}s", t0.elapsed().as_secs_f32()); }
                    if matches!(s, JobState::Done | JobState::Failed(_) | JobState::Cancelled) { break; }
                }
            }
            show("after", &fresh(&d, &rx));
        }
        _ => panic!("bad args"),
    }
}
