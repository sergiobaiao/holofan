use crate::proto::{decode_ctl, encode_ctl, encode_upload_header, parse_list, parse_upload_reply, upload_key, Command, CtlMsg, Status, UploadReply};
use std::fmt;
use std::fs::File;
use std::io::{Read, Write};
use std::path::Path;
use std::net::{Shutdown, SocketAddr, TcpStream};
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::mpsc::Sender;
use std::sync::{Arc, Mutex};
use std::thread::{self, JoinHandle};
use std::time::Duration;

const HELLO: &[u8] = b"C0EEB7C9BAA3C0EEBDF9E5B7";
const HEAD: &[u8] = b"C0EEB7C9BAA3";
const TAIL: &[u8] = b"C0EEBDF9E5B7";
const UP_START: &[u8] = b"B2DDDDEDC0EEBDF9E5B7";
const CHUNK: usize = 0x3C000;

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
    refresh: Arc<AtomicBool>,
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
    s.set_nodelay(true).ok()?;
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
        let refresh = Arc::new(AtomicBool::new(false));
        let (sock2, stop2, refresh2) = (sock.clone(), stop.clone(), refresh.clone());
        let thread = thread::spawn(move || {
            while !stop2.load(Ordering::Relaxed) {
                if let Ok(s) = TcpStream::connect_timeout(&addr, Duration::from_secs(1)) {
                    session(s, &sock2, &stop2, &events);
                    let up = sock2.lock().unwrap().take().is_some();
                    if up && !stop2.load(Ordering::Relaxed) && events.send(DeviceEvent::Disconnected).is_err() { return; }
                }
                if !refresh2.swap(false, Ordering::Relaxed) { sleep_unless(&stop2, 2000); }
            }
        });
        Device { addr, sock, stop, refresh, thread: Some(thread) }
    }

    pub fn send(&self, cmd: Command) -> Result<(), String> {
        let mut g = self.sock.lock().unwrap();
        let s = g.as_mut().ok_or("Not connected")?;
        s.write_all(&encode_ctl(&cmd.payload())).map_err(|e| e.to_string())
    }

    /// The fan sends its list only after the hello: drop the control socket and reconnect at once.
    /// Emits `Disconnected` then `Connected` + a fresh `List`.
    pub fn refresh(&self) {
        let g = self.sock.lock().unwrap();
        if let Some(s) = g.as_ref() {
            self.refresh.store(true, Ordering::Relaxed);
            s.shutdown(Shutdown::Both).ok();
        }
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

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum UploadError { Connect, Reply(UploadReply), Network, Cancelled, File }

impl fmt::Display for UploadError {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        f.write_str(match self {
            UploadError::Connect => "Failed to connect to the device network!",
            UploadError::File => "Failed to open the file!",
            UploadError::Reply(UploadReply::SdError) => "SD card error!",
            UploadError::Reply(UploadReply::Busy) => "Other device is uploading, please try again later!",
            UploadError::Reply(UploadReply::Refused) => "All rights reserved!",
            UploadError::Reply(UploadReply::IllegalDevice) => "Illegal device!",
            // ponytail: Ok/Other(_) never produced by upload_file as Reply; share the generic text
            UploadError::Reply(_) | UploadError::Network | UploadError::Cancelled => "Network disconnected, failed to upload the file!",
        })
    }
}

impl std::error::Error for UploadError {}

/// Upload `path` as `name` on a fresh connection. `cancel` is honoured only before data starts.
pub fn upload_file(addr: SocketAddr, name: &str, path: &Path, progress: &dyn Fn(u64, u64), cancel: &AtomicBool) -> Result<(), UploadError> {
    if cancel.load(Ordering::Relaxed) { return Err(UploadError::Cancelled); }
    let mut f = File::open(path).map_err(|_| UploadError::File)?;
    let total = f.metadata().map_err(|_| UploadError::File)?.len();
    let mut s = TcpStream::connect_timeout(&addr, Duration::from_secs(3)).map_err(|_| UploadError::Connect)?;
    let net = |_| UploadError::Network;
    s.set_nodelay(true).map_err(net)?;
    s.set_read_timeout(Some(Duration::from_secs(5))).map_err(net)?;
    s.set_write_timeout(Some(Duration::from_secs(10))).map_err(net)?;
    let header = encode_upload_header(name.as_bytes());
    s.write_all(UP_START).map_err(net)?;
    s.write_all(&header).map_err(net)?;
    let mut reply = [0u8; 28];
    s.read_exact(&mut reply).map_err(net)?; // EOF/timeout before 28 bytes -> Network
    match parse_upload_reply(&reply, upload_key(&header)) {
        UploadReply::Ok => {}
        r => return Err(UploadError::Reply(r)),
    }
    if cancel.load(Ordering::Relaxed) { return Err(UploadError::Cancelled); }
    progress(0, total);
    let (mut buf, mut sent) = (vec![0u8; CHUNK], 0u64);
    while sent < total {
        let n = f.read(&mut buf).map_err(net)?;
        if n == 0 { return Err(UploadError::Network); } // file shrank
        s.write_all(&buf[..n]).map_err(net)?;
        sent += n as u64;
        progress(sent, total);
    }
    s.write_all(UP_START).map_err(net)?;
    s.shutdown(Shutdown::Write).ok();
    Ok(())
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
