//! `%APPDATA%\holofan\settings.json`. Missing/corrupt -> defaults.
use crate::encode::ColourMode;
use serde::{Deserialize, Serialize};
use std::path::PathBuf;

#[derive(Clone, Copy, Debug, PartialEq, Eq, Serialize, Deserialize)]
pub enum Colour {
    Colorful,
    Common,
    Highlight,
}

impl From<Colour> for ColourMode {
    fn from(c: Colour) -> Self {
        match c {
            Colour::Colorful => ColourMode::Colorful,
            Colour::Common => ColourMode::Common,
            Colour::Highlight => ColourMode::Highlight,
        }
    }
}

#[derive(Clone, Debug, PartialEq, Serialize, Deserialize)]
#[serde(default)]
pub struct Settings {
    pub colour_mode: Colour,
    pub play_seconds: u8,
    pub last_model: Option<u8>,
}

impl Default for Settings {
    fn default() -> Self {
        Settings { colour_mode: Colour::Common, play_seconds: 10, last_model: None }
    }
}

fn path() -> Option<PathBuf> {
    Some(PathBuf::from(std::env::var_os("APPDATA")?).join("holofan").join("settings.json"))
}

impl Settings {
    pub fn load() -> Settings {
        path().and_then(|p| std::fs::read(p).ok()).and_then(|b| serde_json::from_slice(&b).ok()).unwrap_or_default()
    }

    pub fn save(&self) {
        let Some(p) = path() else { return };
        if let Some(d) = p.parent() {
            std::fs::create_dir_all(d).ok();
        }
        if let Ok(j) = serde_json::to_vec_pretty(self) {
            std::fs::write(p, j).ok();
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn corrupt_or_partial_json_gives_defaults() {
        assert!(serde_json::from_slice::<Settings>(b"{nope").is_err());
        let s: Settings = serde_json::from_slice(br#"{"play_seconds":20}"#).unwrap();
        assert_eq!((s.play_seconds, s.colour_mode), (20, Colour::Common));
    }
}
