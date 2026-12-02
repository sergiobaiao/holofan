# AGENTS.md — HoloFan

Instructions for any coding agent (Claude Code, Codex, Gemini, Cursor, …) working in this repo.
`CLAUDE.md` and `GEMINI.md` import this file. Keep this file the single source of truth.

## What this is

HoloFan is a Windows desktop app (Rust + egui) that replaces the vendor tool
`@Windows app(V13.0).exe` (internal name `CN_Hologram`, vendor `LIFEIHAI`) for a
Wi-Fi "3D hologram" spinning LED fan. Goal: **drop a video → drag/resize a circle →
Send**; the app converts the video to the fan's `.BIN` format and uploads it. It also
exposes all the vendor's playback/device/clock settings.

- Owner's fan: **42 cm, model index 12, `42cm-F2(16.5 inch)`, clock version**. v1 supports only model 12.
- The vendor app lives in the parent folder (`..`). Never modify that folder.
- Current progress and open items: **[docs/STATUS.md](docs/STATUS.md)** — read it first.

## Key documents

| File | What |
|---|---|
| `docs/STATUS.md` | Where the work stands, what's next, open questions |
| `docs/superpowers/specs/2026-12-02-holofan-design.md` | Approved design: goals, anti-goals, protocol (§8), UI (§7) |
| `docs/superpowers/plans/2026-12-02-holofan.md` | Implementation plan (11 tasks), global constraints |
| `docs/re/model12.md` | Reverse-engineered video→BIN conversion for model 12 |
| `docs/re/model12_ref.py`, `model12_emu.py` | Python reference packer; capstone emulator of the vendor x86 packing code |
| `docs/re/live-notes.md` | Facts observed on the real fan (status bytes, name limit, …) |
| `docs/re/FUN_*.c` | Ghidra pseudocode of vendor functions (evidence) |

## Build, test, run

```powershell
cargo test                      # all unit + integration tests (needs ffmpeg, see below)
cargo run                       # the app; talks to 192.168.4.1:20320
cargo run --example probe       # read-only: connect, print list + status
cargo run --example live -- <cmd>  # sends ONE command to the REAL fan — see safety rules
```

- ffmpeg: `encode::ffmpeg_path()` = env `HOLOFAN_FFMPEG` → `ffmpeg.exe` next to the exe → `ffmpeg` on PATH.
  Tests default to `D:/3d screen/Windows App V13.0/ffmpeg.exe`.
- `HOLOFAN_ADDR=127.0.0.1:<port>` points the app at another address (e.g. a fake fan).
- The PC must be joined to the fan's own Wi-Fi AP to reach `192.168.4.1`.
- Rust 1.95, edition 2021. Deps: `eframe 0.38`, `rfd`, `serde`, `serde_json` only. Don't add crates for what a few lines do.

## Code map

```
src/proto.rs          pure protocol: frames, length codes, upload key, reply/list parsing, Command, Status, model_name
src/device.rs         Device (control TCP thread, events, send, refresh), upload_file, UploadError
src/encode/mod.rs     probe (ffmpeg stderr), frame_at, convert, LUTs, decimation
src/encode/polar.rs   linear-polar sampling (OpenCV cvLinearPolar semantics, bilinear)
src/encode/model12.rs model-12 packing (byte-exact vs vendor)
src/jobs.rs           sanitize_name/unique_name, Job, JobState, Queue (convert → upload → confirm)
src/settings.rs       persisted settings (%APPDATA%\holofan\settings.json)
src/ui/mod.rs         eframe App: top bar, fan list, transport, preview+circle, send, queue
src/ui/circle.rs      pure circle hit/drag/resize math
src/ui/settings.rs    settings pane (picture, clock, device) + confirm modals
tests/fake_fan.rs     in-process FakeFan + device/upload/queue integration tests
tests/fixtures/       sample.mp4, orient.mp4, pack12_{in,out}_{0,1}.bin (+ make_pack12.py)
examples/             probe.rs (read-only), live.rs (sends commands)
```

## Protocol essentials (full detail: spec §8)

- Control: TCP `192.168.4.1:20320`. Hello `C0EEB7C9BAA3C0EEBDF9E5B7`. Frame = `"C0EEB7C9BAA3"` + `[n/323, (n/17)%19+'c', n%17+'b']` + payload + `"C0EEBDF9E5B7"`.
- The fan sends its `'i'` list (names + 16-byte status) **only right after a hello**; it never pushes updates. Refresh = reconnect (`Device::refresh`).
- Upload: new connection; marker `B2DDDDEDC0EEBDF9E5B7`, header frame with bare file name, keyed reply check, data in `0x3C000` chunks, marker again. Upload `<NAME>.BIN`, then `<NAME>.mp3` if the video has audio.
- Commands: `d` prev, `e` play/pause, `c` next, `g` single loop, `h` list loop, `m`/`l` brightness ±, `p`/`q` rotate CW/CCW, `a` display on/off, `j` **Format Disk**, `k` **Clear Cache**, `C`+secs (5–30), `B`+idx = **Play**, `A`+idx = **Delete**, `b`… clock, `s`… Wi-Fi.
- Status bytes (observed): `raw[0]` = current video index (0-based), `raw[1]` = model. Others: see `docs/re/live-notes.md`. `raw[6]` is **not** a reliable playing flag.
- Names: the fan keeps **8 characters** (FAT 8.3). List is alphabetical.

## Safety rules (non-negotiable)

1. **Never send `j` (Format Disk) or `k` (Clear Cache)** except from the UI after the user confirms. Never in tests, scripts or experiments.
2. Anything that changes the real fan (commands, uploads, deletes, clock, Wi-Fi) needs the **owner's explicit OK in chat for that session**. Read-only probing (`examples/probe.rs`) is fine.
3. Never send `A`/`B` without re-reading the list and resolving the index by name right before sending. Never target the owner's videos in experiments.
4. `a` (display on/off) once left the fan stopped; it needed a manual power-cycle. Avoid it in experiments.
5. Don't modify the vendor folder (`..`). Don't commit secrets. The owner's Wi-Fi password must not be logged.
6. Report upload success only after the name appears in a fresh `'i'` list.

## Working conventions

- Lazy-senior style: least code that works; no speculative abstractions; mark deliberate shortcuts with `// ponytail:` comments naming the ceiling.
- TDD: write the failing test first, then the code. Protocol changes need exact byte-vector tests.
- Keep `cargo test` green with zero warnings.
- Line endings LF (`.gitattributes`). Commit messages: conventional (`feat:`, `fix:`, `docs:`, `test:`, `chore:`).
- Commit/push only when the owner asks. Remote: `origin` (GitHub), branch `main`.
- Facts about the device: mark as **observed** (with evidence) or **inferred**; put new findings in `docs/re/live-notes.md`.
