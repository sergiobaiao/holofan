use holofan::device::{Device, DeviceEvent};
use holofan::proto::{encode_ctl, encode_upload_header, upload_key, Command};
use std::io::{Read, Write};
use std::net::{Shutdown, SocketAddr, TcpListener, TcpStream};
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::mpsc;
use std::sync::{Arc, Mutex};
use std::thread;
use std::time::{Duration, Instant};

const HELLO: &[u8] = b"C0EEB7C9BAA3C0EEBDF9E5B7";
const CTL_TAIL: &[u8] = b"C0EEBDF9E5B7";
const UP_START: &[u8] = b"B2DDDDEDC0EEBDF9E5B7";

#[allow(dead_code)]
#[derive(Clone, Copy)]
pub enum UploadMode { Ok, Busy, SdError, BadKey, CloseMidstream }

struct State {
    list: Vec<String>,
    model: u8,
    commands: Vec<Vec<u8>>,
    uploads: Vec<(String, Vec<u8>)>,
    mode: UploadMode,
    conns: Vec<TcpStream>,
}

pub struct FakeFan {
    addr: SocketAddr,
    st: Arc<Mutex<State>>,
    stop: Arc<AtomicBool>,
}

fn list_frame(st: &State) -> Vec<u8> {
    let mut p = vec![b'i'];
    for n in &st.list {
        p.push(n.len() as u8);
        p.extend_from_slice(n.as_bytes());
    }
    p.extend_from_slice(&[0, st.model, 0, 1, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0]);
    encode_ctl(&p)
}

fn read_until(s: &mut TcpStream, buf: &mut Vec<u8>, end: &[u8]) -> bool {
    let mut b = [0u8; 4096];
    while !buf.ends_with(end) {
        match s.read(&mut b) {
            Ok(0) | Err(_) => return false,
            Ok(n) => buf.extend_from_slice(&b[..n]),
        }
    }
    true
}

fn handle(mut s: TcpStream, st: Arc<Mutex<State>>) {
    s.set_read_timeout(Some(Duration::from_secs(5))).ok();
    let mut first = [0u8; 8];
    if s.read_exact(&mut first).is_err() { return; }
    if &first == b"B2DDDDED" {
        upload(&mut s, st);
        s.shutdown(Shutdown::Both).ok(); // clone in conns keeps the fd alive otherwise
        return;
    }
    // control: rest of hello, then list, then record frames
    let mut buf = first.to_vec();
    if !read_until(&mut s, &mut buf, CTL_TAIL) || buf != HELLO { return; }
    let frame = list_frame(&st.lock().unwrap());
    s.write_all(&frame).ok();
    loop {
        buf.clear();
        if !read_until(&mut s, &mut buf, CTL_TAIL) { return; }
        // payload = after 12 head + 3 len chars, before tail
        st.lock().unwrap().commands.push(buf[15..buf.len() - 12].to_vec());
    }
}

fn upload(s: &mut TcpStream, st: Arc<Mutex<State>>) {
    let mut rest = [0u8; 12];
    if s.read_exact(&mut rest).is_err() || &rest != b"C0EEBDF9E5B7" { return; }
    let mut hdr = Vec::new();
    if !read_until(s, &mut hdr, CTL_TAIL) { return; }
    let name = String::from_utf8_lossy(&hdr[11..hdr.len() - 12]).into_owned();
    let mode = st.lock().unwrap().mode;
    let mut reply = b"B2DDDDED\x00ke\x00\x00\x00\x00\x00C0EEBDF9E5B7".to_vec();
    match mode {
        UploadMode::Busy => reply[12] = 2,
        UploadMode::SdError => reply[12] = 1,
        UploadMode::BadKey => {
            reply[11] = 1;
            reply[12..16].copy_from_slice(&(upload_key(&hdr) ^ 1).to_be_bytes());
        }
        _ => {}
    }
    s.write_all(&reply).ok();
    match mode {
        UploadMode::Ok => {
            let mut data = Vec::new();
            if read_until(s, &mut data, UP_START) {
                data.truncate(data.len() - UP_START.len());
                st.lock().unwrap().uploads.push((name, data));
            }
        }
        UploadMode::CloseMidstream => {
            let mut got = 0;
            let mut b = [0u8; 4096];
            while got < 100_000 {
                match s.read(&mut b) {
                    Ok(0) | Err(_) => break,
                    Ok(n) => got += n,
                }
            }
            // socket dropped here
        }
        _ => {}
    }
}

#[allow(dead_code)]
impl FakeFan {
    pub fn start(list: &[&str], model: u8) -> FakeFan {
        let l = TcpListener::bind("127.0.0.1:0").unwrap();
        l.set_nonblocking(true).unwrap();
        let addr = l.local_addr().unwrap();
        let st = Arc::new(Mutex::new(State {
            list: list.iter().map(|s| s.to_string()).collect(),
            model,
            commands: vec![],
            uploads: vec![],
            mode: UploadMode::Ok,
            conns: vec![],
        }));
        let stop = Arc::new(AtomicBool::new(false));
        let (st2, stop2) = (st.clone(), stop.clone());
        thread::spawn(move || {
            while !stop2.load(Ordering::Relaxed) {
                match l.accept() {
                    Ok((s, _)) => {
                        s.set_nonblocking(false).ok();
                        if let Ok(c) = s.try_clone() { st2.lock().unwrap().conns.push(c); }
                        let st3 = st2.clone();
                        thread::spawn(move || handle(s, st3));
                    }
                    Err(_) => thread::sleep(Duration::from_millis(20)),
                }
            }
        });
        FakeFan { addr, st, stop }
    }
    pub fn addr(&self) -> SocketAddr { self.addr }
    pub fn received_commands(&self) -> Vec<Vec<u8>> { self.st.lock().unwrap().commands.clone() }
    pub fn set_list(&self, list: &[&str]) { self.st.lock().unwrap().list = list.iter().map(|s| s.to_string()).collect(); }
    pub fn drop_connections(&self) {
        for c in self.st.lock().unwrap().conns.drain(..) { c.shutdown(Shutdown::Both).ok(); }
    }
    pub fn upload_reply(&self, m: UploadMode) { self.st.lock().unwrap().mode = m; }
    pub fn uploaded_files(&self) -> Vec<(String, Vec<u8>)> { self.st.lock().unwrap().uploads.clone() }
}

impl Drop for FakeFan {
    fn drop(&mut self) {
        self.stop.store(true, Ordering::Relaxed);
        self.drop_connections();
    }
}

fn wait_for(rx: &mpsc::Receiver<DeviceEvent>, secs: u64, f: impl Fn(&DeviceEvent) -> bool) -> DeviceEvent {
    let end = Instant::now() + Duration::from_secs(secs);
    loop {
        let left = end.saturating_duration_since(Instant::now());
        match rx.recv_timeout(left) {
            Ok(e) if f(&e) => return e,
            Ok(_) => {}
            Err(_) => panic!("timed out waiting for event"),
        }
    }
}

#[test]
fn device_receives_list() {
    let fan = FakeFan::start(&["A", "B"], 12);
    let (tx, rx) = mpsc::channel();
    let _d = Device::start(fan.addr(), tx);
    wait_for(&rx, 2, |e| *e == DeviceEvent::Connected);
    match wait_for(&rx, 2, |e| matches!(e, DeviceEvent::List { .. })) {
        DeviceEvent::List { names, status } => {
            assert_eq!(names, ["A", "B"]);
            assert_eq!(status.model, 12);
        }
        _ => unreachable!(),
    }
}

#[test]
fn device_sends_command() {
    let fan = FakeFan::start(&["A"], 12);
    let (tx, rx) = mpsc::channel();
    let d = Device::start(fan.addr(), tx);
    wait_for(&rx, 2, |e| matches!(e, DeviceEvent::List { .. }));
    d.send(Command::Next).unwrap();
    let end = Instant::now() + Duration::from_secs(2);
    while fan.received_commands().is_empty() && Instant::now() < end {
        thread::sleep(Duration::from_millis(20));
    }
    assert_eq!(fan.received_commands(), vec![b"c".to_vec()]);
}

#[test]
fn device_reconnects() {
    let fan = FakeFan::start(&["A"], 12);
    let (tx, rx) = mpsc::channel();
    let _d = Device::start(fan.addr(), tx);
    wait_for(&rx, 2, |e| matches!(e, DeviceEvent::List { .. })); // fake has registered the conn
    fan.drop_connections();
    wait_for(&rx, 5, |e| *e == DeviceEvent::Disconnected);
    wait_for(&rx, 5, |e| *e == DeviceEvent::Connected);
}

#[test]
fn device_send_when_down_errs() {
    let (tx, _rx) = mpsc::channel();
    let l = TcpListener::bind("127.0.0.1:0").unwrap();
    let a = l.local_addr().unwrap();
    drop(l);
    let d = Device::start(a, tx);
    assert_eq!(d.send(Command::Next), Err("Not connected".to_string()));
}

#[test]
fn fake_upload_ok_records_file() {
    let fan = FakeFan::start(&[], 12);
    let mut s = TcpStream::connect(fan.addr()).unwrap();
    let hdr = encode_upload_header(b"T.BIN");
    s.write_all(UP_START).unwrap();
    s.write_all(&hdr).unwrap();
    let mut r = [0u8; 28];
    s.read_exact(&mut r).unwrap();
    assert_eq!(r[12], 0);
    s.write_all(b"hello").unwrap();
    s.write_all(UP_START).unwrap();
    let end = Instant::now() + Duration::from_secs(2);
    while fan.uploaded_files().is_empty() && Instant::now() < end {
        thread::sleep(Duration::from_millis(20));
    }
    assert_eq!(fan.uploaded_files(), vec![("T.BIN".to_string(), b"hello".to_vec())]);
}

#[test]
fn fake_close_midstream_really_closes() {
    let fan = FakeFan::start(&[], 12);
    fan.upload_reply(UploadMode::CloseMidstream);
    let mut s = TcpStream::connect(fan.addr()).unwrap();
    s.set_write_timeout(Some(Duration::from_secs(5))).unwrap();
    s.write_all(UP_START).unwrap();
    s.write_all(&encode_upload_header(b"X.BIN")).unwrap();
    let mut r = [0u8; 28];
    s.read_exact(&mut r).unwrap();
    let chunk = vec![0u8; 1 << 20];
    let t = Instant::now();
    let mut failed = false;
    while t.elapsed() < Duration::from_secs(5) {
        if let Err(e) = s.write_all(&chunk) {
            // a write timeout means the peer is still open but not reading
            failed = !matches!(e.kind(), std::io::ErrorKind::TimedOut | std::io::ErrorKind::WouldBlock);
            break;
        }
    }
    assert!(failed, "write never errored: fake did not close");
}
