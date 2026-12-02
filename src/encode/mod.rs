//! Video -> .BIN for fan model 12. Spec: docs/re/model12.md.
mod model12;
mod polar;

pub use model12::{pack_model12, FRAME_SIZE};
pub use polar::{polar, Circle};

use std::fs::File;
use std::io::{BufWriter, ErrorKind, Read, Write};
use std::path::{Path, PathBuf};
use std::process::{Command, Stdio};
use std::sync::atomic::{AtomicBool, Ordering};

#[derive(Clone, Debug, PartialEq)]
pub struct VideoInfo {
    pub width: u32,
    pub height: u32,
    pub duration_s: f64,
    pub has_audio: bool,
    pub fps: f64,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum ColourMode {
    Colorful,
    Common,
    Highlight,
}

/// `HOLOFAN_FFMPEG`, else `ffmpeg.exe` next to our exe, else `ffmpeg` on PATH.
pub fn ffmpeg_path() -> PathBuf {
    if let Some(p) = std::env::var_os("HOLOFAN_FFMPEG") {
        return p.into();
    }
    std::env::current_exe()
        .ok()
        .and_then(|e| Some(e.parent()?.join("ffmpeg.exe")))
        .filter(|p| p.is_file())
        .unwrap_or_else(|| "ffmpeg".into())
}

fn ffmpeg() -> Command {
    let mut c = Command::new(ffmpeg_path());
    #[cfg(windows)]
    {
        use std::os::windows::process::CommandExt;
        c.creation_flags(0x0800_0000); // CREATE_NO_WINDOW
    }
    c
}

fn run(c: &mut Command) -> Result<std::process::Output, String> {
    c.stdin(Stdio::null()).output().map_err(|e| format!("Cannot run ffmpeg: {e}"))
}

/// Parse `ffmpeg -i src`. Reports the DISPLAY size (ffmpeg autorotates, so a +-90 displaymatrix swaps w/h).
pub fn probe(src: &Path) -> Result<VideoInfo, String> {
    let out = run(ffmpeg().arg("-hide_banner").arg("-i").arg(src))?;
    parse_probe(&String::from_utf8_lossy(&out.stderr))
}

fn parse_probe(err: &str) -> Result<VideoInfo, String> {
    let stream = |kind: &str| err.lines().find(|l| l.contains("Stream #") && l.contains(kind) && !l.contains("attached pic"));
    let video = stream("Video:").ok_or("Not a video file")?;
    let parts: Vec<&str> = video.split(", ").collect();
    let (mut width, mut height) = parts
        .iter()
        .find_map(|p| {
            let (w, h) = p.split_whitespace().next()?.split_once('x')?;
            Some((w.parse().ok()?, h.parse().ok()?)).filter(|&(w, h): &(u32, u32)| w > 0 && h > 0)
        })
        .ok_or("Not a video file")?;
    let rot = err
        .split_once("rotation of ")
        .and_then(|(_, r)| r.split_whitespace().next()?.parse::<f64>().ok())
        .unwrap_or(0.0);
    if (rot.abs().round() as i64) % 180 == 90 {
        std::mem::swap(&mut width, &mut height);
    }
    let rate = |unit: &str| parts.iter().find_map(|p| p.trim().strip_suffix(unit)?.trim().parse::<f64>().ok());
    let fps = rate(" fps").or_else(|| rate(" tbr")).filter(|f| *f > 0.0).ok_or("Unknown frame rate")?;
    let duration_s = err
        .split_once("Duration: ")
        .and_then(|(_, d)| {
            let mut hms = d.split(',').next()?.split(':').map(|v| v.trim().parse::<f64>());
            Some(hms.next()?.ok()? * 3600.0 + hms.next()?.ok()? * 60.0 + hms.next()?.ok()?)
        })
        .unwrap_or(0.0);
    Ok(VideoInfo { width, height, duration_s, has_audio: stream("Audio:").is_some(), fps })
}

/// One bgr24 frame at `t` seconds (preview).
pub fn frame_at(src: &Path, t: f64, info: &VideoInfo) -> Result<Vec<u8>, String> {
    let out = run(ffmpeg()
        .args(["-v", "error", "-ss", &format!("{t:.3}"), "-i"])
        .arg(src)
        .args(["-map", "0:v:0", "-frames:v", "1", "-f", "rawvideo", "-pix_fmt", "bgr24", "-"]))?;
    let n = (info.width * info.height * 3) as usize;
    if out.stdout.len() < n {
        return Err(format!("No frame at {t:.2} s"));
    }
    Ok(out.stdout[..n].to_vec())
}

/// Gamma LUT, model12.md §2.2.
pub fn lut(mode: ColourMode) -> [u8; 256] {
    std::array::from_fn(|j| {
        let j = j as u32;
        (match mode {
            ColourMode::Colorful => (j * (j + 1) * (j + 1)) >> 16,
            ColourMode::Common => (j * (j + 1)) >> 8,
            ColourMode::Highlight if j <= 180 => (j * (j + 1)) >> 7,
            ColourMode::Highlight => 255,
        }) as u8
    })
}

struct Decimator {
    acc: f32,
    ratio: f32,
}

impl Decimator {
    /// Vendor rule (§2.6), float32: 30 fps keeps {0} ∪ {n : n mod 5 ∈ {2,4}}; fps <= 12 keeps all.
    fn new(fps: f64) -> Self {
        Decimator { acc: 0.0, ratio: (fps as f32 - 12.0) / 12.0 }
    }
    fn keep(&mut self) -> bool {
        if self.acc > 1.0 {
            self.acc -= 1.0;
            false
        } else {
            self.acc += self.ratio;
            true
        }
    }
}

fn part(p: &Path) -> PathBuf {
    let mut s = p.as_os_str().to_owned();
    s.push(".part");
    s.into()
}

/// Circle cx, cy, r are truncated to integers first (vendor parity). BIN is written to `<out_bin>.part`
/// and renamed on success; a failure never touches a pre-existing `out_bin`.
pub fn convert(
    src: &Path,
    circle: Circle,
    mode: ColourMode,
    out_bin: &Path,
    out_mp3: Option<&Path>,
    progress: &dyn Fn(f32),
    cancel: &AtomicBool,
) -> Result<(), String> {
    let circle = Circle { cx: circle.cx.trunc(), cy: circle.cy.trunc(), r: circle.r.trunc() };
    let tmp_bin = part(out_bin);
    let r = convert_bin(src, circle, mode, &tmp_bin, progress, cancel).and_then(|info| match out_mp3 {
        // ponytail: silent video -> no mp3 (ffmpeg would fail with "no streams").
        Some(mp3) if info.has_audio => {
            let o = run(ffmpeg().args(["-v", "error", "-y", "-i"]).arg(src).args(["-vn", "-f", "mp3"]).arg(mp3))?;
            if o.status.success() {
                Ok(())
            } else {
                let _ = std::fs::remove_file(mp3);
                Err(format!("MP3 failed: {}", String::from_utf8_lossy(&o.stderr).trim()))
            }
        }
        _ => Ok(()),
    });
    let r = r.and_then(|()| std::fs::rename(&tmp_bin, out_bin).map_err(|e| format!("{}: {e}", out_bin.display())));
    match r {
        Ok(()) => progress(1.0),
        Err(_) => {
            let _ = std::fs::remove_file(&tmp_bin);
        }
    }
    r
}

fn convert_bin(
    src: &Path,
    circle: Circle,
    mode: ColourMode,
    out_bin: &Path,
    progress: &dyn Fn(f32),
    cancel: &AtomicBool,
) -> Result<VideoInfo, String> {
    let info = probe(src)?;
    let lut = lut(mode);
    let total = (info.duration_s * info.fps).max(1.0);
    let mut out = BufWriter::new(File::create(out_bin).map_err(|e| format!("{}: {e}", out_bin.display()))?);
    let mut child = ffmpeg()
        .args(["-v", "error", "-i"])
        .arg(src)
        .args(["-map", "0:v:0", "-f", "rawvideo", "-pix_fmt", "bgr24", "-"])
        .stdin(Stdio::null())
        .stdout(Stdio::piped())
        .stderr(Stdio::null())
        .spawn()
        .map_err(|e| format!("Cannot run ffmpeg: {e}"))?;
    let mut stdout = child.stdout.take().unwrap();
    let mut buf = vec![0u8; (info.width * info.height * 3) as usize];
    let mut dec = Decimator::new(info.fps);
    let (mut read, mut kept) = (0u32, 0u32);
    let r = loop {
        if cancel.load(Ordering::Relaxed) {
            break Err("Cancelled".to_string());
        }
        match stdout.read_exact(&mut buf) {
            Ok(()) => {}
            Err(e) if e.kind() == ErrorKind::UnexpectedEof => break Ok(()),
            Err(e) => break Err(format!("Reading video: {e}")),
        }
        read += 1;
        progress((read as f64 / total).min(0.99) as f32);
        if !dec.keep() {
            continue;
        }
        let mut p = polar(&buf, info.width, info.height, circle, model12::W, model12::H);
        for px in p.chunks_exact_mut(3) {
            px.swap(0, 2); // BGR -> RGB
        }
        p.iter_mut().for_each(|b| *b = lut[*b as usize]);
        if let Err(e) = out.write_all(&pack_model12(&p)) {
            break Err(format!("{}: {e}", out_bin.display()));
        }
        kept += 1;
    };
    if r.is_err() {
        let _ = child.kill();
    }
    let ok = child.wait().map(|s| s.success()).unwrap_or(false);
    r?;
    if !ok || kept == 0 {
        return Err("ffmpeg could not decode the video".into());
    }
    out.flush().map_err(|e| format!("{}: {e}", out_bin.display()))?;
    Ok(info)
}

#[cfg(test)]
mod tests {
    use super::*;

    fn fixture(name: &str) -> PathBuf {
        Path::new(env!("CARGO_MANIFEST_DIR")).join("tests/fixtures").join(name)
    }

    /// Tests use `HOLOFAN_FFMPEG`, defaulting to the vendor folder's ffmpeg.exe.
    fn need_ffmpeg() {
        if std::env::var_os("HOLOFAN_FFMPEG").is_none() {
            std::env::set_var("HOLOFAN_FFMPEG", "D:/3d screen/Windows App V13.0/ffmpeg.exe");
        }
        let p = PathBuf::from(std::env::var_os("HOLOFAN_FFMPEG").unwrap());
        assert!(p.is_file(), "ffmpeg not found at {p:?}; set HOLOFAN_FFMPEG");
    }

    fn tmp(name: &str) -> PathBuf {
        std::env::temp_dir().join(format!("holofan-{}-{name}", std::process::id()))
    }

    #[test]
    fn lut_values() {
        assert_eq!(lut(ColourMode::Common)[128], 64);
        assert_eq!(lut(ColourMode::Common)[255], 255);
        assert_eq!(lut(ColourMode::Colorful)[128], 32);
        assert_eq!(lut(ColourMode::Highlight)[180], 254);
        assert_eq!(lut(ColourMode::Highlight)[181], 255);
    }

    #[test]
    fn decimate_30fps() {
        let mut d = Decimator::new(30.0);
        let kept: Vec<usize> = (0..120).filter(|_| d.keep()).collect();
        let want: Vec<usize> = (0..120).filter(|n| *n == 0 || n % 5 == 2 || n % 5 == 4).collect();
        assert_eq!(kept, want);
        let mut d = Decimator::new(10.0);
        assert!((0..50).all(|_| d.keep()));
    }

    #[test]
    fn polar_outside_source_is_black() {
        let src = [255u8; 2 * 2 * 3];
        let c = Circle { cx: 1.0, cy: 1.0, r: 100.0 };
        let p = polar(&src, 2, 2, c, 112, 512);
        assert_eq!(p.len(), 112 * 512 * 3);
        for row in 0..512 {
            assert_eq!(&p[row * 336 + 111 * 3..row * 336 + 336], &[0, 0, 0], "row {row}");
        }
        assert_eq!(&p[0..3], &[255, 255, 255]); // centre is inside
    }

    #[test]
    fn polar_orientation() {
        // 200x200 BGR, centre (100,100), r=100. Red square at +x (right), green at +y (below on screen).
        let (w, h) = (200usize, 200usize);
        let mut src = vec![0u8; w * h * 3];
        for dy in -3i32..=3 {
            for dx in -3i32..=3 {
                let red = ((100 + dy) as usize * w + (160 + dx) as usize) * 3;
                src[red + 2] = 255;
                let green = ((160 + dy) as usize * w + (100 + dx) as usize) * 3;
                src[green + 1] = 255;
            }
        }
        let p = polar(&src, w as u32, h as u32, Circle { cx: 100.0, cy: 100.0, r: 100.0 }, 112, 512);
        let argmax = |ch: usize| {
            (0..512 * 112).max_by_key(|&i| (p[i * 3 + ch], std::cmp::Reverse(i))).map(|i| (i / 112, i % 112)).unwrap()
        };
        let (rrow, rcol) = argmax(2);
        let (grow, gcol) = argmax(1);
        // radius 60/100 of 112 columns = 67.2; angle 0 -> row 0 (wraps), 90° clockwise -> row 128.
        assert!(rrow <= 8 || rrow >= 504, "red row {rrow}");
        assert!((grow as i32 - 128).abs() <= 8, "green row {grow}");
        assert!((rcol as i32 - 67).abs() <= 3, "red col {rcol}");
        assert!((gcol as i32 - 67).abs() <= 3, "green col {gcol}");
        // and nothing red near row 128 / green near row 0
        assert_eq!(p[(128 * 112 + 67) * 3 + 2], 0);
        assert_eq!(p[67 * 3 + 1], 0);
    }

    #[test]
    fn pack_matches_vendor_emulation() {
        for n in 0..2 {
            let inp = std::fs::read(fixture(&format!("pack12_in_{n}.bin"))).unwrap();
            let want = std::fs::read(fixture(&format!("pack12_out_{n}.bin"))).unwrap();
            let got = pack_model12(&inp);
            assert_eq!(got.len(), FRAME_SIZE);
            assert!(got == want, "frame {n} differs at byte {:?}", got.iter().zip(&want).position(|(a, b)| a != b));
        }
    }

    #[test]
    fn probe_sample() {
        need_ffmpeg();
        let i = probe(&fixture("sample.mp4")).unwrap();
        assert_eq!((i.width, i.height, i.fps, i.has_audio), (640, 480, 30.0, true));
        assert!((i.duration_s - 4.02).abs() < 0.01, "{}", i.duration_s);
        assert_eq!(frame_at(&fixture("sample.mp4"), 1.0, &i).unwrap().len(), 640 * 480 * 3);
    }

    #[test]
    fn probe_reports_no_audio() {
        need_ffmpeg();
        let out = tmp("noaudio.mp4");
        let st = std::process::Command::new(ffmpeg_path())
            .args(["-v", "error", "-y", "-f", "lavfi", "-i", "testsrc=d=1:size=160x120:rate=25"])
            .arg(&out)
            .status()
            .unwrap();
        assert!(st.success());
        let i = probe(&out).unwrap();
        let _ = std::fs::remove_file(&out);
        assert_eq!((i.width, i.height, i.fps, i.has_audio), (160, 120, 25.0, false));
    }

    #[test]
    fn probe_rejects_non_video() {
        need_ffmpeg();
        let e = probe(&Path::new(env!("CARGO_MANIFEST_DIR")).join("Cargo.toml")).unwrap_err();
        assert_eq!(e, "Not a video file");
    }

    #[test]
    fn convert_sample_frame_count_and_size() {
        need_ffmpeg();
        let (bin, mp3) = (tmp("sample.BIN"), tmp("sample.mp3"));
        let last = std::cell::Cell::new(0f32);
        let t = std::time::Instant::now();
        let c = Circle { cx: 320.0, cy: 240.0, r: 240.0 };
        convert(&fixture("sample.mp4"), c, ColourMode::Common, &bin, Some(&mp3), &|f| last.set(f), &AtomicBool::new(false))
            .unwrap();
        eprintln!("convert sample.mp4: {:?}", t.elapsed());
        let len = std::fs::metadata(&bin).unwrap().len();
        let mp3_len = std::fs::metadata(&mp3).map(|m| m.len()).unwrap_or(0);
        let _ = (std::fs::remove_file(&bin), std::fs::remove_file(&mp3));
        assert_eq!(len, 49 * FRAME_SIZE as u64);
        assert_eq!(len, 6_322_176);
        assert!(mp3_len > 0, "no mp3");
        assert_eq!(last.get(), 1.0);
    }

    #[test]
    fn convert_cancel() {
        need_ffmpeg();
        let bin = tmp("cancel.BIN");
        let c = Circle { cx: 320.0, cy: 240.0, r: 240.0 };
        let r = convert(&fixture("sample.mp4"), c, ColourMode::Common, &bin, None, &|_| {}, &AtomicBool::new(true));
        assert_eq!(r, Err("Cancelled".into()));
        assert!(!bin.exists());
    }

    const ROT: &str = "Input #0, mov,mp4, from 'p.mp4':
  Duration: 00:00:02.00, start: 0.000000, bitrate: 1000 kb/s
  Stream #0:0[0x1](und): Video: h264 (High), yuv420p, 1920x1080, 900 kb/s, 30 fps, 30 tbr, 90k tbn (default)
      Side data:
        displaymatrix: rotation of -90.00 degrees
";

    #[test]
    fn parse_probe_swaps_rotated() {
        let i = parse_probe(ROT).unwrap();
        assert_eq!((i.width, i.height), (1080, 1920));
        let i = parse_probe(&ROT.replace("-90.00", "90.00")).unwrap();
        assert_eq!((i.width, i.height), (1080, 1920));
        let i = parse_probe(&ROT.replace("-90.00", "180.00")).unwrap();
        assert_eq!((i.width, i.height), (1920, 1080));
        let i = parse_probe(&ROT.replace("  Side data:
        displaymatrix: rotation of -90.00 degrees
", "")).unwrap();
        assert_eq!((i.width, i.height), (1920, 1080));
    }

    #[test]
    fn parse_probe_ignores_cover_art() {
        let s = "  Duration: 00:00:02.00, start: 0
  Stream #0:0: Audio: mp3, 44100 Hz, stereo
  Stream #0:1: Video: mjpeg, yuvj420p, 500x500, 90k tbr (attached pic)
";
        assert_eq!(parse_probe(s), Err("Not a video file".to_string()));
    }

    #[test]
    fn convert_failure_keeps_existing_and_leaves_no_part() {
        need_ffmpeg();
        let (bin, mp3) = (tmp("keep.BIN"), tmp("nodir").join("x.mp3"));
        std::fs::write(&bin, b"old").unwrap();
        let c = Circle { cx: 320.0, cy: 240.0, r: 240.0 };
        let r = convert(&fixture("sample.mp4"), c, ColourMode::Common, &bin, None, &|_| {}, &AtomicBool::new(true));
        assert!(r.is_err());
        assert_eq!(std::fs::read(&bin).unwrap(), b"old");
        assert!(!part(&bin).exists());
        // mp3 step fails (missing dir): error, old BIN untouched, no .part, no mp3
        let r = convert(&fixture("sample.mp4"), c, ColourMode::Common, &bin, Some(&mp3), &|_| {}, &AtomicBool::new(false));
        assert!(r.is_err());
        assert_eq!(std::fs::read(&bin).unwrap(), b"old");
        assert!(!part(&bin).exists() && !mp3.exists());
        std::fs::remove_file(&bin).ok();
    }
}
