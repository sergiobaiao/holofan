use eframe::egui;
use holofan::ui::App;
use std::net::SocketAddr;

fn main() -> eframe::Result {
    let addr: SocketAddr = std::env::var("HOLOFAN_ADDR")
        .map(|s| s.parse().expect("HOLOFAN_ADDR must be ip:port"))
        .unwrap_or_else(|_| "192.168.4.1:20320".parse().unwrap());
    let viewport = egui::ViewportBuilder::default().with_title("HoloFan").with_inner_size([1100.0, 700.0]).with_min_inner_size([1000.0, 650.0]);
    eframe::run_native("HoloFan", eframe::NativeOptions { viewport, ..Default::default() }, Box::new(move |cc| Ok(Box::new(App::new(addr, cc.egui_ctx.clone())))))
}
