//! Settings pane (spec §7.1): Picture, Device and (clock fans only) Clock groups.
use crate::device::Device;
use crate::proto::Command;
use eframe::egui::{self, Color32};
use std::time::{Duration, Instant};

const NOTE_FOR: Duration = Duration::from_secs(3);

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum SettingsAction { BrightDown, BrightUp, RotateCcw, RotateCw, Power, ClearCache, FormatDisk, ClockOn(bool), NeedleWhite(bool), Dial(u8), ClockTime(u32) }

pub fn settings_command(a: SettingsAction) -> Command {
    match a {
        SettingsAction::BrightDown => Command::BrightDown,
        SettingsAction::BrightUp => Command::BrightUp,
        SettingsAction::RotateCcw => Command::RotateCcw,
        SettingsAction::RotateCw => Command::RotateCw,
        SettingsAction::Power => Command::Power,
        SettingsAction::ClearCache => Command::ClearCache,
        SettingsAction::FormatDisk => Command::FormatDisk,
        SettingsAction::ClockOn(v) => Command::ClockOn(v),
        SettingsAction::NeedleWhite(v) => Command::NeedleWhite(v),
        SettingsAction::Dial(d) => Command::Dial(d),
        SettingsAction::ClockTime(t) => Command::ClockTime(t),
    }
}

/// Vendor dialog rule: both fields 8-16 characters. ASCII only (the fan takes raw bytes, length is one byte).
pub fn validate_wifi(ssid: &str, password: &str) -> Result<(), String> {
    if ![ssid, password].iter().all(|s| s.is_ascii()) {
        return Err("ASCII characters only".into());
    }
    if [ssid, password].iter().all(|s| (8..=16).contains(&s.len())) { Ok(()) } else { Err("8-16 characters".into()) }
}

enum Confirm { Action(SettingsAction), Wifi(String, String) }

#[derive(Default)]
pub struct Pane {
    ssid: String,
    password: String,
    confirm: Option<Confirm>,
    focus_cancel: bool,
    show_pw: bool,
    wifi_seen: bool,
    note: Option<(String, Instant)>,
    hms: [u32; 3],
}

impl Pane {
    /// Fan asked for Wi-Fi settings: prefill its current password, leave SSID to the user.
    /// Only the first request acts (the fan may repeat it on every reconnect); returns true if the pane should open.
    pub fn wifi_request(&mut self, current_password: String) -> bool {
        if std::mem::replace(&mut self.wifi_seen, true) {
            return false;
        }
        if self.password.is_empty() {
            self.password = current_password;
        }
        true
    }

    fn ask(&mut self, c: Confirm) {
        self.confirm = Some(c);
        self.focus_cancel = true;
    }

    fn send(&mut self, device: &Device, c: Command) {
        let msg = device.send(c).map_or_else(|e| e, |()| "Sent".into());
        self.note = Some((msg, Instant::now()));
    }

    pub fn show(&mut self, ui: &mut egui::Ui, device: &Device, link_ok: bool, is_clock: bool) {
        use SettingsAction::*;
        ui.heading("Settings");
        ui.add_enabled_ui(link_ok && self.confirm.is_none(), |ui| {
            ui.label("Picture");
            ui.horizontal(|ui| {
                for (t, a) in [("Brightness \u{2212}", BrightDown), ("Brightness +", BrightUp)] {
                    if ui.button(t).clicked() {
                        self.send(device, settings_command(a));
                    }
                }
            });
            ui.horizontal(|ui| {
                for (t, a) in [("Rotate \u{21BA}", RotateCcw), ("Rotate \u{21BB}", RotateCw), ("Display On/Off", Power)] {
                    if ui.button(t).clicked() {
                        self.send(device, settings_command(a));
                    }
                }
            });
            if is_clock {
                ui.separator();
                ui.label("Clock");
                ui.horizontal(|ui| {
                    for (t, a) in [("Clock On", ClockOn(true)), ("Clock Off", ClockOn(false)), ("Needle White", NeedleWhite(true)), ("Needle Black", NeedleWhite(false))] {
                        if ui.button(t).clicked() {
                            self.send(device, settings_command(a));
                        }
                    }
                });
                ui.horizontal(|ui| {
                    for (t, d) in [("Digital", 0), ("Symbol", 1), ("Constellation", 2), ("Zodiac", 3)] {
                        if ui.button(t).clicked() {
                            self.send(device, settings_command(Dial(d)));
                        }
                    }
                });
                ui.horizontal(|ui| {
                    ui.label("Power-on time");
                    for (v, max) in self.hms.iter_mut().zip([23, 59, 59]) {
                        ui.add(egui::DragValue::new(v).range(0..=max));
                    }
                    if ui.button("Apply").clicked() {
                        let [h, m, s] = self.hms;
                        self.send(device, settings_command(ClockTime(h * 3600 + m * 60 + s)));
                    }
                });
            }
            ui.separator();
            ui.label("Device");
            ui.horizontal(|ui| {
                ui.label("Wi-Fi name");
                ui.add(egui::TextEdit::singleline(&mut self.ssid).char_limit(16).desired_width(120.0));
            });
            ui.horizontal(|ui| {
                ui.label("Password");
                ui.add(egui::TextEdit::singleline(&mut self.password).password(!self.show_pw).char_limit(16).desired_width(100.0));
                ui.checkbox(&mut self.show_pw, "show");
            });
            if ui.button("Apply Wi-Fi").clicked() {
                match validate_wifi(&self.ssid, &self.password) {
                    Ok(()) => self.ask(Confirm::Wifi(self.ssid.clone(), self.password.clone())),
                    Err(e) => self.note = Some((e, Instant::now())),
                }
            }
            ui.horizontal(|ui| {
                if ui.button("Clear Cache").clicked() {
                    self.ask(Confirm::Action(ClearCache));
                }
                if ui.button(egui::RichText::new("Format Disk").color(Color32::LIGHT_RED)).clicked() {
                    self.ask(Confirm::Action(FormatDisk));
                }
            });
        });
        if self.note.as_ref().is_some_and(|(_, t)| t.elapsed() > NOTE_FOR) {
            self.note = None;
        }
        if let Some((m, _)) = &self.note {
            ui.label(m);
        }
    }

    /// Confirm modal; the command is sent only from its confirm button.
    pub fn dialog(&mut self, ctx: &egui::Context, device: &Device, link_ok: bool) {
        let Some(c) = &self.confirm else { return };
        let (title, text, label, red) = match c {
            Confirm::Action(SettingsAction::FormatDisk) => ("Format Disk", "Format Disk erases every video on the fan. This cannot be undone.".to_string(), "Format Disk", true),
            Confirm::Action(SettingsAction::ClearCache) => ("Clear Cache", "Clear Cache on the fan?".to_string(), "Clear Cache", false),
            Confirm::Action(_) => unreachable!("only ClearCache/FormatDisk are confirmed"),
            Confirm::Wifi(s, _) => ("Change Wi-Fi", format!("Change the fan's Wi-Fi to '{s}'? You will need to reconnect this PC to the new network."), "Change Wi-Fi", false),
        };
        let (mut close, mut go) = (false, false);
        egui::Window::new(title).collapsible(false).resizable(false).anchor(egui::Align2::CENTER_CENTER, [0.0, 0.0]).show(ctx, |ui| {
            ui.label(text);
            ui.horizontal(|ui| {
                let cancel = ui.button("Cancel");
                if std::mem::take(&mut self.focus_cancel) {
                    cancel.request_focus(); // Cancel is the default
                }
                close = cancel.clicked() || ui.input(|i| i.key_pressed(egui::Key::Escape));
                let t = if red { egui::RichText::new(label).color(Color32::LIGHT_RED) } else { egui::RichText::new(label) };
                go = ui.add_enabled(link_ok, egui::Button::new(t)).clicked();
            });
        });
        if go {
            match self.confirm.take() {
                Some(Confirm::Action(a)) => self.send(device, settings_command(a)),
                Some(Confirm::Wifi(ssid, password)) => self.send(device, Command::Wifi { ssid, password }),
                None => {}
            }
        } else if close {
            self.confirm = None;
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn wifi_validation() {
        assert_eq!(validate_wifi("ab", "12345678"), Err("8-16 characters".to_string()));
        assert_eq!(validate_wifi("MyFan123", "12345678"), Ok(()));
        assert_eq!(validate_wifi("MyFan123", ""), Err("8-16 characters".to_string()));
        assert_eq!(validate_wifi("MyFan123", &"x".repeat(17)), Err("8-16 characters".to_string()));
        assert!(validate_wifi("MyFan123", &"x".repeat(16)).is_ok());
        assert!(validate_wifi("MyFan12\u{e9}", "12345678").is_err());
    }

    #[test]
    fn wifi_request_first_only() {
        let mut p = Pane::default();
        assert!(p.wifi_request("oldpass12".into()));
        assert_eq!(p.password, "oldpass12");
        p.password = "typed1234".into();
        assert!(!p.wifi_request("oldpass12".into()));
        assert_eq!(p.password, "typed1234");
    }

    #[test]
    fn actions_map_to_commands() {
        use SettingsAction::*;
        let m = |a| settings_command(a);
        assert_eq!(m(BrightDown), Command::BrightDown);
        assert_eq!(m(BrightUp), Command::BrightUp);
        assert_eq!(m(RotateCcw), Command::RotateCcw);
        assert_eq!(m(RotateCw), Command::RotateCw);
        assert_eq!(m(Power), Command::Power);
        assert_eq!(m(ClearCache), Command::ClearCache);
        assert_eq!(m(FormatDisk), Command::FormatDisk);
        assert_eq!(m(ClockOn(true)), Command::ClockOn(true));
        assert_eq!(m(NeedleWhite(false)), Command::NeedleWhite(false));
        assert_eq!(m(Dial(3)), Command::Dial(3));
        assert_eq!(m(ClockTime(3 * 3600 + 4 * 60 + 5)), Command::ClockTime(11045));
    }
}
