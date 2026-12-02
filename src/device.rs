use crate::proto::{decode_ctl, encode_ctl, parse_list, Command, CtlMsg, Status};
use std::io::{Read, Write};
use std::net::{Shutdown, SocketAddr, TcpStream};
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::mpsc::Sender;
use std::sync::{Arc, Mutex};
use std::thread::{self, JoinHandle};
use std::time::Duration;

const HELLO: &[u8] = b"C0EEB7C9BAA3C0EEBDF9E5B7";
const HEAD: &[u8] = b"C0EEB7C9BAA3";
const TAIL: &[u8] = b"C0EEBDF9E5B7";

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum DeviceEvent {
    Connected,
    Disconnected,
    List { names: Vec<String>, status: Status },
    WifiRequest { current_password: String },
}

pub struct Device {
    addr: SocketAddr,
    sock: Arc<Mutex<Option<TcpStream>>>,
    stop: Arc<AtomicBool>,
    thread: Option<JoinHandle<()>>,
}

fn find(h: &[u8], n: &[u8], from: usize) -> Option<usize> {
    h.get(from..)?.windows(n.len()).position(|w| w == n).map(|i| i + from)
}

/// Cut complete valid frames off the front of `buf`. Leaves partial data in place.
fn take_frames(buf: &mut Vec<u8>) -> Vec<CtlMsg> {
    let mut out = Vec::new();
    loop {
        match find(buf, HEAD, 0) {
            None => {
                // keep a possible partial header at the end
                let keep = HEAD.len() - 1;
                if buf.len() > keep { buf.drain(..buf.len() - keep); }
                return out;
            }
            Some(h) => { buf.drain(..h); }
        }
        let mut from = HEAD.len();
        let mut cut = None;
        while let Some(t) = find(buf, TAIL, from) {
            let end = t + TAIL.len();
            if let Some(m) = decode_ctl(&buf[..end]) { cut = Some((end, m)); break; }
            from = t + 1;
        }
        if let Some((end, m)) = cut {
            buf.drain(..end);
            out.push(m);
        } else if let Some(n) = find(buf, HEAD, 1) {
            buf.drain(..n); // garbage frame; resync on next header
        } else {
            return out; // ponytail: no cap on a never-completing frame; fan frames are tiny
        }
    }
}

fn sleep_unless(stop: &AtomicBool, ms: u64) {
    for _ in 0..ms / 50 {
        if stop.load(Ordering::Relaxed) { return; }
        thread::sleep(Duration::from_millis(50));
    }
}

fn session(mut s: TcpStream, sock: &Mutex<Option<TcpStream>>, stop: &AtomicBool, ev: &Sender<DeviceEvent>) -> Option<()> {
    s.write_all(HELLO).ok()?;
    s.set_read_timeout(Some(Duration::from_millis(500))).ok()?;
    *sock.lock().unwrap() = Some(s.try_clone().ok()?);
    ev.send(DeviceEvent::Connected).ok()?;
    let (mut buf, mut chunk) = (Vec::new(), [0u8; 4096]);
    while !stop.load(Ordering::Relaxed) {
        match s.read(&mut chunk) {
            Ok(0) => break,
            Ok(n) => buf.extend_from_slice(&chunk[..n]),
            Err(e) if matches!(e.kind(), std::io::ErrorKind::WouldBlock | std::io::ErrorKind::TimedOut) => continue,
            Err(_) => break,
        }
        for m in take_frames(&mut buf) {
            let e = match m.kind {
                b'i' => {
                    let (names, status) = parse_list(&m.data);
                    DeviceEvent::List { names, status }
                }
                b'r' => DeviceEvent::WifiRequest { current_password: String::from_utf8_lossy(&m.data).into_owned() },
                _ => continue, // 'v' counterfeit warning etc.
            };
            ev.send(e).ok()?;
        }
    }
    Some(())
}

impl Device {
    pub fn start(addr: SocketAddr, events: Sender<DeviceEvent>) -> Device {
        let sock = Arc::new(Mutex::new(None));
        let stop = Arc::new(AtomicBool::new(false));
        let (sock2, stop2) = (sock.clone(), stop.clone());
        let thread = thread::spawn(move || {
            while !stop2.load(Ordering::Relaxed) {
                if let Ok(s) = TcpStream::connect_timeout(&addr, Duration::from_secs(1)) {
                    session(s, &sock2, &stop2, &events);
                    let up = sock2.lock().unwrap().take().is_some();
                    if up && !stop2.load(Ordering::Relaxed) && events.send(DeviceEvent::Disconnected).is_err() { return; }
                }
                sleep_unless(&stop2, 2000);
            }
        });
        Device { addr, sock, stop, thread: Some(thread) }
    }

    pub fn send(&self, cmd: Command) -> Result<(), String> {
        let mut g = self.sock.lock().unwrap();
        let s = g.as_mut().ok_or("Not connected")?;
        s.write_all(&encode_ctl(&cmd.payload())).map_err(|e| e.to_string())
    }

    pub fn addr(&self) -> SocketAddr { self.addr }
}

impl Drop for Device {
    fn drop(&mut self) {
        self.stop.store(true, Ordering::Relaxed);
        if let Some(s) = self.sock.lock().unwrap().as_ref() { s.shutdown(Shutdown::Both).ok(); }
        if let Some(t) = self.thread.take() { t.join().ok(); }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn frames_split_merged_and_garbage() {
        let a = encode_ctl(b"ixx");
        let b = encode_ctl(b"rpw");
        let mut all = b"junk".to_vec();
        all.extend_from_slice(&a);
        all.extend_from_slice(&b);
        // merged, delivered in 5-byte pieces (split everywhere)
        let (mut buf, mut got) = (Vec::new(), Vec::new());
        for c in all.chunks(5) {
            buf.extend_from_slice(c);
            got.extend(take_frames(&mut buf));
        }
        assert_eq!(got.iter().map(|m| (m.kind, m.data.clone())).collect::<Vec<_>>(),
                   vec![(b'i', b"xx".to_vec()), (b'r', b"pw".to_vec())]);
        // merged in one go
        let mut buf = all.clone();
        assert_eq!(take_frames(&mut buf).len(), 2);
        // bad-length frame followed by good one: resync
        let mut bad = encode_ctl(b"iab");
        bad[14] += 1;
        let mut buf = bad;
        buf.extend_from_slice(&a);
        let got = take_frames(&mut buf);
        assert_eq!(got.len(), 1);
        assert_eq!(got[0].data, b"xx");
    }
}
