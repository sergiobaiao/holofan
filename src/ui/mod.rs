//! Main window. Spec §7.1. Settings pane lives in settings.rs.
pub mod circle;
pub mod settings;

use crate::device::{Device, DeviceEvent};
use crate::encode::{frame_at, probe, Circle, VideoInfo};
use crate::jobs::{sanitize_name, Job, JobState, Queue};
use crate::proto::{model_name, Command, Status};
use crate::settings::{Colour, Settings};
use circle::Hit;
use eframe::egui::{self, Color32, Pos2, Rect, Sense, Vec2};
use std::net::SocketAddr;
use std::path::PathBuf;
use std::sync::mpsc::{channel, Receiver, Sender};
use std::sync::{Arc, Mutex};
use std::time::{Duration, Instant};

const SUPPORTED_MODEL: u8 = 12;
const DOWN_AFTER: Duration = Duration::from_secs(3);
const SCRUB_DEBOUNCE: Duration = Duration::from_millis(150);
const PREVIEW_MAX: u32 = 960;
const RING_GRAB_PX: f32 = 12.0;

enum FrameMsg {
    Probed(u64, VideoInfo),
    Frame(u64, [usize; 2], Vec<u8>),
    Err(u64, String),
}

struct Video {
    gen: u64,
    path: PathBuf,
    info: Option<VideoInfo>,
    circle: Circle,
    tex: Option<egui::TextureHandle>,
    want_t: f64,
    asked_t: f64,
    changed: Instant,
    busy: bool,
    drag: Option<Hit>,
    err: Option<String>,
}

struct Row {
    id: u64,
    name: String,
    state: JobState,
}

pub struct App {
    ctx: egui::Context,
    device: Arc<Device>,
    dev_rx: Receiver<DeviceEvent>,
    queue: Queue,
    job_rx: Receiver<(u64, JobState)>,
    fan_list: Arc<Mutex<Vec<String>>>,
    names: Vec<String>,
    status: Option<Status>,
    connected: bool,
    down_since: Option<Instant>,
    settings: Settings,
    show_settings: bool,
    list_loop: bool,
    video: Option<Video>,
    gen: u64,
    frame_tx: Sender<FrameMsg>,
    frame_rx: Receiver<FrameMsg>,
    name: String,
    rows: Vec<Row>,
    next_id: u64,
    confirm_delete: Option<(usize, String)>,
    pane: settings::Pane,
}

impl App {
    pub fn new(addr: SocketAddr, ctx: egui::Context) -> App {
        let (dev_tx, dev_rx) = channel();
        let (job_tx, job_rx) = channel();
        let (frame_tx, frame_rx) = channel();
        let device = Arc::new(Device::start(addr, dev_tx));
        let fan_list = Arc::new(Mutex::new(Vec::new()));
        let d2 = device.clone();
        let queue = Queue::start(addr, fan_list.clone(), job_tx, Arc::new(move || d2.refresh()));
        let settings = Settings::load();
        let next_id = std::time::SystemTime::now()
            .duration_since(std::time::UNIX_EPOCH)
            .map_or(1, |d| d.as_millis() as u64);
        App {
            ctx,
            device,
            dev_rx,
            queue,
            job_rx,
            fan_list,
            names: Vec::new(),
            status: None,
            connected: false,
            down_since: Some(Instant::now()),
            settings,
            show_settings: false,
            list_loop: true,
            video: None,
            gen: 0,
            frame_tx,
            frame_rx,
            name: String::new(),
            rows: Vec::new(),
            next_id,
            confirm_delete: None,
            pane: settings::Pane::default(),
        }
    }

    /// Connected, or disconnected for <= 3 s (the queue's refresh() bounces the socket every 2 s).
    fn link_ok(&self) -> bool {
        self.connected || self.down_since.is_some_and(|t| t.elapsed() <= DOWN_AFTER)
    }

    fn model(&self) -> Option<u8> {
        self.status.as_ref().map(|s| s.model)
    }

    fn drain(&mut self) {
        while let Ok(e) = self.dev_rx.try_recv() {
            match e {
                DeviceEvent::Connected => {
                    self.connected = true;
                    self.down_since = None;
                }
                DeviceEvent::Disconnected => {
                    self.connected = false;
                    self.down_since.get_or_insert_with(Instant::now);
                }
                DeviceEvent::List { names, status } => {
                    *self.fan_list.lock().unwrap() = names.clone();
                    self.names = names;
                    if self.settings.last_model != Some(status.model) {
                        self.settings.last_model = Some(status.model);
                        self.settings.save();
                    }
                    self.list_loop = status.list_loop;
                    self.status = Some(status);
                }
                DeviceEvent::WifiRequest { current_password } => {
                    if self.pane.wifi_request(current_password) {
                        self.show_settings = true;
                    }
                }
            }
        }
        while let Ok((id, st)) = self.job_rx.try_recv() {
            if let Some(r) = self.rows.iter_mut().find(|r| r.id == id) {
                if let JobState::Renamed(n) = &st {
                    r.name = n.clone();
                }
                r.state = st;
            }
        }
        while let Ok(m) = self.frame_rx.try_recv() {
            let Some(v) = self.video.as_mut() else { continue };
            match m {
                FrameMsg::Probed(g, info) if g == v.gen => {
                    v.circle = circle::default_circle(info.width, info.height);
                    v.info = Some(info);
                }
                FrameMsg::Frame(g, size, rgb) if g == v.gen => {
                    v.busy = false;
                    v.err = None;
                    let img = egui::ColorImage::from_rgb(size, &rgb);
                    v.tex = Some(self.ctx.load_texture("frame", img, egui::TextureOptions::LINEAR));
                }
                FrameMsg::Err(g, e) if g == v.gen => {
                    v.busy = false;
                    v.err = Some(e);
                }
                _ => {}
            }
        }
    }

    fn open(&mut self, path: PathBuf) {
        self.gen += 1;
        let stem = path.file_stem().map(|s| s.to_string_lossy().into_owned()).unwrap_or_default();
        self.name = sanitize_name(&stem);
        let (gen, tx, p) = (self.gen, self.frame_tx.clone(), path.clone());
        std::thread::spawn(move || match probe(&p) {
            Ok(info) => {
                tx.send(FrameMsg::Probed(gen, info.clone())).ok();
                send_frame(&tx, gen, &p, 0.0, &info);
            }
            Err(e) => {
                tx.send(FrameMsg::Err(gen, e)).ok();
            }
        });
        self.video = Some(Video {
            gen,
            path,
            info: None,
            circle: Circle { cx: 0.0, cy: 0.0, r: 0.0 },
            tex: None,
            want_t: 0.0,
            asked_t: 0.0,
            changed: Instant::now(),
            busy: true,
            drag: None,
            err: None,
        });
    }

    /// Debounced scrubber: one ffmpeg at a time, only for the latest wanted time.
    fn pump_frames(&mut self) {
        let Some(v) = self.video.as_mut() else { return };
        let Some(info) = v.info.clone() else { return };
        if !v.busy && v.want_t != v.asked_t && v.changed.elapsed() >= SCRUB_DEBOUNCE {
            v.busy = true;
            v.asked_t = v.want_t;
            let (gen, tx, p, t) = (v.gen, self.frame_tx.clone(), v.path.clone(), v.want_t);
            std::thread::spawn(move || send_frame(&tx, gen, &p, t, &info));
        }
    }

    fn send_cmd(&self, c: Command) {
        self.device.send(c).ok(); // not connected -> buttons are disabled anyway
    }

    fn send_job(&mut self) {
        let Some(v) = &self.video else { return };
        let id = self.next_id;
        self.next_id += 1;
        let name = sanitize_name(&self.name);
        self.rows.push(Row { id, name: name.clone(), state: JobState::Queued });
        self.queue.push(Job { id, src: v.path.clone(), name, circle: v.circle, mode: self.settings.colour_mode.into() });
    }
}

fn send_frame(tx: &Sender<FrameMsg>, gen: u64, p: &std::path::Path, t: f64, info: &VideoInfo) {
    let m = match frame_at(p, t, info) {
        Ok(bgr) => {
            let (w, h) = (info.width as usize, info.height as usize);
            let step = (info.width.max(info.height) / PREVIEW_MAX + 1) as usize;
            let (ow, oh) = (w / step, h / step);
            let mut rgb = Vec::with_capacity(ow * oh * 3);
            for y in 0..oh {
                for x in 0..ow {
                    let i = ((y * step) * w + x * step) * 3;
                    rgb.extend_from_slice(&[bgr[i + 2], bgr[i + 1], bgr[i]]);
                }
            }
            FrameMsg::Frame(gen, [ow, oh], rgb)
        }
        Err(e) => FrameMsg::Err(gen, e),
    };
    tx.send(m).ok();
}

fn state_text(s: &JobState) -> (String, Option<f32>) {
    match s {
        JobState::Queued => ("Queued".into(), None),
        JobState::Converting(p) => (format!("Converting {:.0}%", p * 100.0), Some(*p)),
        JobState::Renamed(n) => (format!("Renamed to {n}"), None),
        JobState::Uploading(p) => (format!("Uploading {:.0}%", p * 100.0), Some(*p)),
        JobState::Confirming => ("Confirming on the fan...".into(), Some(1.0)),
        JobState::Done => ("Done".into(), Some(1.0)),
        JobState::Failed(e) => (format!("Failed: {e}"), None),
        JobState::Cancelled => ("Cancelled".into(), None),
    }
}

/// Current index of `name`: `idx` if still there, else wherever it moved, else None.
fn resolve_delete(names: &[String], idx: usize, name: &str) -> Option<usize> {
    if names.get(idx).is_some_and(|n| n == name) {
        return Some(idx);
    }
    names.iter().position(|n| n == name)
}

fn can_cancel(s: &JobState) -> bool {
    matches!(s, JobState::Queued | JobState::Converting(_) | JobState::Renamed(_)) || matches!(s, JobState::Uploading(p) if *p <= 0.0)
}

fn finished(s: &JobState) -> bool {
    matches!(s, JobState::Done | JobState::Failed(_) | JobState::Cancelled)
}

/// Dark veil over the frame outside the circle: ring of quads between the circle and a far circle.
fn veil(painter: &egui::Painter, rect: Rect, c: Pos2, r: f32) {
    const N: usize = 96;
    let far = 2.0 * (rect.width() + rect.height());
    let col = Color32::from_black_alpha(150);
    let mut m = egui::Mesh::default();
    for i in 0..N {
        let (s, k) = (i as f32 / N as f32 * std::f32::consts::TAU).sin_cos();
        m.colored_vertex(c + Vec2::new(k, s) * r, col);
        m.colored_vertex(c + Vec2::new(k, s) * far, col);
    }
    for i in 0..N as u32 {
        let (a, b, a2, b2) = (2 * i, 2 * i + 1, 2 * ((i + 1) % N as u32), 2 * ((i + 1) % N as u32) + 1);
        m.add_triangle(a, b, b2);
        m.add_triangle(a, b2, a2);
    }
    painter.add(egui::Shape::mesh(m));
}

impl App {
    fn top_bar(&mut self, ui: &mut egui::Ui) {
        ui.horizontal(|ui| {
            let model = self.status.as_ref().map(|s| model_name(s.model));
            let (col, text) = if !self.link_ok() {
                (Color32::LIGHT_RED, "Not connected \u{2014} join the fan's Wi-Fi".to_string())
            } else if let Some(m) = model {
                (if self.connected { Color32::LIGHT_GREEN } else { Color32::YELLOW }, format!("{} \u{2014} {m}", if self.connected { "Connected" } else { "Reconnecting..." }))
            } else {
                (Color32::YELLOW, "Connecting...".to_string())
            };
            ui.colored_label(col, format!("\u{25CF} {text}"));
            ui.with_layout(egui::Layout::right_to_left(egui::Align::Center), |ui| {
                if ui.button("\u{2699} Settings").clicked() {
                    self.show_settings = !self.show_settings;
                }
            });
        });
    }

    fn fan_pane(&mut self, ui: &mut egui::Ui) {
        ui.heading("On the fan");
        let ok = self.link_ok();
        ui.add_enabled_ui(ok, |ui| {
            egui::ScrollArea::vertical().max_height((ui.available_height() - 170.0).max(60.0)).show(ui, |ui| {
                let cur = self.status.as_ref().map(|s| s.current as usize);
                for (i, n) in self.names.clone().iter().enumerate() {
                    let playing = cur == Some(i); // vendor never offers Play/Delete on the playing row
                    ui.horizontal(|ui| {
                        ui.label(format!("{:02} {n}{}", i + 1, if playing { "  \u{25B6} Playing" } else { "" }));
                        ui.with_layout(egui::Layout::right_to_left(egui::Align::Center), |ui| {
                            // A = delete, B = play (vendor strings); 0-based index (status current is 0-based).
                            let tip = |t| if playing { "Currently playing" } else { t };
                            if ui.add_enabled(!playing, egui::Button::new("\u{1F5D1}")).on_hover_text(tip("Delete")).on_disabled_hover_text(tip("Delete")).clicked() {
                                self.confirm_delete = Some((i, n.clone()));
                            }
                            if ui.add_enabled(!playing, egui::Button::new("\u{25B6}")).on_hover_text(tip("Play")).on_disabled_hover_text(tip("Play")).clicked() {
                                self.send_cmd(Command::VideoB(i as u8));
                            }
                        });
                    });
                }
            });
            ui.separator();
            ui.horizontal(|ui| {
                if ui.button("\u{23EE}").clicked() {
                    self.send_cmd(Command::Prev);
                }
                if ui.button("\u{23EF}").clicked() {
                    self.send_cmd(Command::PlayPause);
                }
                if ui.button("\u{23ED}").clicked() {
                    self.send_cmd(Command::Next);
                }
            });
            ui.horizontal(|ui| {
                if ui.radio_value(&mut self.list_loop, false, "Single").clicked() {
                    self.send_cmd(Command::SingleLoop);
                }
                if ui.radio_value(&mut self.list_loop, true, "List").clicked() {
                    self.send_cmd(Command::ListLoop);
                }
            });
            ui.horizontal(|ui| {
                ui.add(egui::Slider::new(&mut self.settings.play_seconds, 5..=30).text("s / video"));
                if ui.button("Apply").clicked() {
                    self.send_cmd(Command::PlaySeconds(self.settings.play_seconds));
                    self.settings.save();
                }
            });
        });
    }

    fn controls(&mut self, ui: &mut egui::Ui) {
        if let Some(v) = self.video.as_mut() {
            if let Some(dur) = v.info.as_ref().map(|i| i.duration_s).filter(|d| *d > 0.0) {
                ui.horizontal(|ui| {
                    ui.spacing_mut().slider_width = (ui.available_width() - 90.0).max(100.0);
                    let r = ui.add(egui::Slider::new(&mut v.want_t, 0.0..=dur).show_value(false));
                    if r.changed() {
                        v.changed = Instant::now();
                    }
                    ui.label(format!("{:.1} / {:.1} s", v.want_t, dur));
                });
            }
        }
        ui.horizontal(|ui| {
            ui.label("Name:");
            ui.add(egui::TextEdit::singleline(&mut self.name).desired_width(200.0));
            let before = self.settings.colour_mode;
            egui::ComboBox::from_id_salt("colour").selected_text(format!("{:?}", self.settings.colour_mode)).show_ui(ui, |ui| {
                for c in [Colour::Colorful, Colour::Common, Colour::Highlight] {
                    ui.selectable_value(&mut self.settings.colour_mode, c, format!("{c:?}"));
                }
            });
            if before != self.settings.colour_mode {
                self.settings.save();
            }
            let why = if self.video.as_ref().is_none_or(|v| v.info.is_none()) {
                Some("Open a video first")
            } else if !self.link_ok() {
                Some("Connect to the fan first")
            } else if self.model().is_none() {
                Some("Waiting for the fan…")
            } else if self.model() != Some(SUPPORTED_MODEL) {
                Some("This fan model is not supported yet")
            } else {
                None
            };
            let btn = ui.add_enabled(why.is_none(), egui::Button::new("Send to fan"));
            if let Some(w) = why {
                btn.on_disabled_hover_text(w);
                if w.starts_with("This") {
                    ui.colored_label(Color32::LIGHT_RED, w);
                }
            } else if btn.clicked() {
                self.send_job();
            }
        });
        ui.separator();
        ui.horizontal(|ui| {
            ui.label("Queue");
            if self.rows.iter().any(|r| finished(&r.state)) && ui.small_button("Clear finished").clicked() {
                self.rows.retain(|r| !finished(&r.state));
            }
        });
        egui::ScrollArea::vertical().max_height(110.0).auto_shrink([false, true]).show(ui, |ui| {
            for r in &self.rows {
                ui.horizontal(|ui| {
                    ui.label(&r.name);
                    let (t, p) = state_text(&r.state);
                    match p {
                        Some(p) => {
                            ui.add(egui::ProgressBar::new(p).desired_width(140.0));
                            ui.label(t);
                        }
                        None if matches!(r.state, JobState::Failed(_)) => {
                            ui.colored_label(Color32::LIGHT_RED, t);
                        }
                        None => {
                            ui.label(t);
                        }
                    }
                    if can_cancel(&r.state) && ui.small_button("Cancel").clicked() {
                        self.queue.cancel(r.id);
                    }
                });
            }
        });
    }

    fn preview(&mut self, ui: &mut egui::Ui) {
        ui.horizontal(|ui| {
            if ui.button("Open...").clicked() {
                if let Some(p) = rfd::FileDialog::new().add_filter("Video", &["mp4", "mov", "mkv", "avi", "webm", "m4v", "wmv", "gif"]).pick_file() {
                    self.open(p);
                }
            }
            ui.label("Drop a video here (or Open...)");
        });
        let avail = ui.available_size();
        let Some(v) = self.video.as_mut() else { return };
        if let Some(e) = &v.err {
            ui.colored_label(Color32::LIGHT_RED, e);
        }
        let (Some(info), Some(tex)) = (v.info.as_ref(), v.tex.as_ref()) else {
            if v.err.is_none() {
                ui.spinner();
            }
            return;
        };
        let (w, h) = (info.width, info.height);
        let k = (avail.x / w as f32).min(avail.y / h as f32).max(0.01);
        let (rect, resp) = ui.allocate_exact_size(Vec2::new(w as f32 * k, h as f32 * k), Sense::click_and_drag());
        let src = |p: Pos2| ((p.x - rect.min.x) / k, (p.y - rect.min.y) / k);
        let tol = RING_GRAB_PX / k;
        let mut c = v.circle;
        if resp.drag_started() {
            v.drag = ui.input(|i| i.pointer.press_origin()).map(|p| circle::hit(c, src(p), tol));
        }
        if resp.dragged() {
            match (v.drag, resp.interact_pointer_pos()) {
                (Some(Hit::Inside), _) => {
                    let d = resp.drag_delta() / k;
                    c = circle::drag_move(c, d.x, d.y, w, h);
                }
                (Some(Hit::Ring), Some(p)) => c = circle::drag_ring(c, src(p), w, h),
                _ => {}
            }
        }
        if resp.drag_stopped() {
            v.drag = None;
        }
        if resp.hovered() {
            let s = ui.input(|i| i.smooth_scroll_delta.y);
            if s != 0.0 {
                c = circle::wheel(c, s / 50.0, w, h);
            }
            if let Some(p) = resp.hover_pos() {
                match v.drag.unwrap_or_else(|| circle::hit(c, src(p), tol)) {
                    Hit::Ring => ui.ctx().set_cursor_icon(egui::CursorIcon::ResizeNeSw),
                    Hit::Inside => ui.ctx().set_cursor_icon(egui::CursorIcon::Grab),
                    Hit::Outside => {}
                }
            }
        }
        v.circle = c;
        let painter = ui.painter_at(rect);
        painter.image(tex.id(), rect, Rect::from_min_max(Pos2::ZERO, Pos2::new(1.0, 1.0)), Color32::WHITE);
        let centre = rect.min + Vec2::new(c.cx, c.cy) * k;
        veil(&painter, rect, centre, c.r * k);
        painter.circle_stroke(centre, c.r * k, egui::Stroke::new(2.0, Color32::YELLOW));
    }

    fn delete_dialog(&mut self, ctx: &egui::Context) {
        let Some((i0, name)) = self.confirm_delete.clone() else { return };
        // The list refreshes under us: follow the name, close if it is gone.
        let Some(i) = resolve_delete(&self.names, i0, &name) else {
            self.confirm_delete = None;
            return;
        };
        let ok = self.link_ok();
        egui::Window::new("Delete video").collapsible(false).resizable(false).anchor(egui::Align2::CENTER_CENTER, [0.0, 0.0]).show(ctx, |ui| {
            ui.label(format!("Delete {name} from the fan?"));
            ui.horizontal(|ui| {
                let cancel = ui.button("Cancel");
                if ui.memory(|m| m.focused().is_none()) {
                    cancel.request_focus(); // Cancel is the default
                }
                if cancel.clicked() {
                    self.confirm_delete = None;
                }
                if ui.add_enabled(ok, egui::Button::new("Delete")).clicked() {
                    self.send_cmd(Command::VideoA(i as u8));
                    self.confirm_delete = None;
                }
            });
        });
    }
}

impl eframe::App for App {
    fn ui(&mut self, ui: &mut egui::Ui, _frame: &mut eframe::Frame) {
        let ctx = ui.ctx().clone();
        ctx.request_repaint_after(Duration::from_millis(100));
        self.drain();
        self.pump_frames();
        if let Some(p) = ctx.input(|i| i.raw.dropped_files.first().and_then(|f| Some(f.path().to_path_buf()))) {
            self.open(p);
        }
        egui::Panel::top("bar").show(ui, |ui| self.top_bar(ui));
        egui::Panel::left("fan").default_size(260.0).show(ui, |ui| self.fan_pane(ui));
        if self.show_settings {
            let ok = self.link_ok();
            egui::Panel::right("settings").default_size(240.0).show(ui, |ui| self.pane.show(ui, &self.device, ok, self.status.as_ref().is_some_and(|s| s.is_clock)));
        }
        egui::Panel::bottom("controls").show(ui, |ui| self.controls(ui));
        egui::CentralPanel::default().show(ui, |ui| self.preview(ui));
        self.delete_dialog(&ctx);
        self.pane.dialog(&ctx, &self.device, self.link_ok());
    }
}

#[cfg(test)]
mod tests {
    use super::resolve_delete;

    #[test]
    fn resolve_delete_follows_name() {
        let n = |v: &[&str]| v.iter().map(|s| s.to_string()).collect::<Vec<_>>();
        assert_eq!(resolve_delete(&n(&["A", "B", "C"]), 1, "B"), Some(1));
        assert_eq!(resolve_delete(&n(&["B", "A", "C"]), 1, "B"), Some(0));
        assert_eq!(resolve_delete(&n(&["A", "C"]), 1, "B"), None);
        assert_eq!(resolve_delete(&n(&[]), 3, "B"), None);
    }
}
