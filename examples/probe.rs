use holofan::device::Device;
use std::sync::mpsc;
use std::time::{Duration, Instant};

fn main() {
    let (tx, rx) = mpsc::channel();
    let _d = Device::start("192.168.4.1:20320".parse().unwrap(), tx);
    let end = Instant::now() + Duration::from_secs(5);
    while let Ok(e) = rx.recv_timeout(end.saturating_duration_since(Instant::now())) {
        println!("{e:?}");
    }
}
