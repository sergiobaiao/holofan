# HoloFan — one-step video uploader for Wi-Fi hologram LED fans

Date: 2026-12-02
Status: approved by owner 2026-12-02

## 1. Intent

The owner runs a Wi-Fi "3D hologram" LED fan. The vendor's Windows tool
(`@Windows app(V13.0).exe`, internal name `CN_Hologram`, vendor `LIFEIHAI`,
MFC/C++, 2022) makes getting a video onto the fan a multi-step chore:

1. Open video → pick a circle area → choose output name + brightness curve → decode to `.BIN` (+ `.mp3`).
2. Click upload → hunt for the generated `.BIN` in a file dialog → upload.

The owner wants this replaced by one flow: **drop video → adjust circle → Send**.
The `.BIN` becomes an invisible implementation detail. The owner adjusts the
circle on **every** video, so that step stays, but inline.

## 2. Goals

- G1. One screen, one action per video: drop/open → drag/resize circle on a preview → Send. Conversion and upload run automatically, with progress.
- G2. Same screen shows the videos already on the fan (from the device's list message) and the live connection state.
- G3. Output bit-compatible with what the vendor app produces, so the fan accepts it and it looks identical.
- G4. Single native Windows `.exe` (Rust) + bundled `ffmpeg.exe`. No installer, no runtime.

## 3. Non-goals (v1)

- Other OSes, phone app, web UI.
- Video editing beyond the circle (no trim, text, effects). Owner confirmed only the area is adjusted.
- Reordering the fan's playlist (no known protocol command for it).
- Fan models other than the owner's (see §9, open question Q1) — architecture must allow adding them later.

## 4. Anti-goals (fail even if it "works")

- Anything that can leave the fan in a broken state (half-written file reported as success, corrupted SD card). Upload errors must be surfaced, never swallowed.
- Making the user see, name or find `.BIN` / `.mp3` files.
- Output that looks different on the fan from the vendor app's output (wrong colors, mirrored, rotated, wrong speed).
- Breaking the vendor app: it stays usable side by side; HoloFan does not touch its folder.

## 5. Constraints

- PC must be joined to the fan's own Wi-Fi AP; device is always `192.168.4.1:20320` (TCP).
- Only one uploader at a time (device replies "busy" otherwise).
- Rust 1.95 is installed. `ffmpeg.exe` (2020 build) is available in the vendor folder; ship a copy next to the exe.
- Vendor app is the only spec. All protocol/format facts below come from REA/Ghidra decompilation of the vendor exe (SHA256 `9a5476c4…1d7e`); raw pseudocode is in `docs/re/`.

## 6. Approaches considered

| | Approach | Trade-off |
|---|---|---|
| A | Python + PySide6 + OpenCV desktop app | Fastest to iterate; ~100 MB bundle |
| B | Browser UI + local helper | Pretty, phone-ready later; two moving parts, little benefit since PC must be on fan Wi-Fi anyway |
| C | C# / WPF | Native feel; OpenCV awkward from C#, most code |
| D | **Rust + egui, ffmpeg for decoding (chosen)** | Small fast exe, strong correctness; slower iteration during RE |

Owner chose **D, Rust from the start** (declined a Python-prototype hybrid).
Decision within D: do **not** use Rust OpenCV bindings (painful on Windows).
`cvLinearPolar` is reimplemented in Rust (it is a simple per-pixel mapping);
ffmpeg is used only for decoding frames and extracting audio.

## 7. Design

### 7.1 Screen (single window, egui)

```
┌───────────────────────────────────────────────────────────────┐
│ ● Connected — 42cm-F2 · playing · list loop    [⚙ Settings]   │
├──────────────────────┬────────────────────────────────────────┤
│ On the fan           │  Drop a video here (or Open…)          │
│  01 sunset      ▶ 🗑 │  ┌──────────────────────────────┐      │
│  02 logo        ▶ 🗑 │  │   frame preview   ◯ drag     │      │
│  03 promo  ▶Playing  │  │                  ◯ resize    │      │
│                      │  └──────────────────────────────┘      │
│ [◀◀] [▶/❚❚] [▶▶] …   │  frame scrubber ───●──────────        │
│                      │  Name: sunset2     [ Send to fan ]     │
│                      │  Queue: promo2 ▓▓▓▓░░ uploading 62%    │
└──────────────────────┴────────────────────────────────────────┘
```

- Drop or Open a video → first frame shown with a circle (default: largest centered circle). Drag inside = move, drag edge = resize. Scrubber shows other frames so the circle can be checked over time.
- Name defaults to the video's file stem, sanitized (see §8.4). Editable.
- **Send** → job joins a queue; user can immediately load the next video. Each job: convert → upload BIN → upload MP3. Progress per job. Cancel allowed while converting; during upload follow the device's lock semantics (vendor: "uploading is locked and cannot be cancelled").
- Left pane: fan's video list + status, refreshed from device messages. Per-row actions (play, delete) and the **Playing** controls below it: ⏮ Last · ⏯ Play/Pause · ⏭ Next · Single loop / List loop toggle · "seconds per video" (5–30).
- **Settings** pane (⚙, slides over the right side), all vendor settings kept, grouped:
  - *Picture:* Brightness − / +, Rotate ↺ / ↻ (CW/CCW adjust), display On/Off.
  - *Clock* (shown only if the fan reports a clock version): Clock on/off, needle White/Black, dial Digital/Symbol/Constellation/Zodiac, power-on display time H:M:S.
  - *Device:* Wi-Fi name/password, Clear Cache, Format Disk. Clear Cache and Format Disk require a confirmation dialog naming what is lost ("Format Disk erases every video on the fan").
- Colour mode for conversion (vendor names): **Colorful** (`i·(i+1)²>>16`), **Common** (`i·(i+1)>>8`, default), **Highlight** (`i·(i+1)>>7`, clamp). Small dropdown next to Send; remembered between runs.

### 7.2 Architecture

Single crate, a few modules, no plugin system:

- `proto` — framing, length encodings, upload key hash, message parsing. Pure functions, unit-tested against byte vectors.
- `device` — background thread: connect loop to `192.168.4.1:20320`, hello, read loop → events (`VideoList`, `Status`, `WifiRequest`, `Disconnected`); command sender; upload routine on a second socket.
- `encode` — ffmpeg subprocess (raw `bgr24` frames on stdout), frame-rate decimation to 12 fps, linear-polar mapping, RGB swap, gamma LUT, per-model packing → `.BIN` bytes; ffmpeg audio → `.mp3`. Temp files in `%TEMP%\holofan\`, deleted after successful upload.
- `models` — per-fan-model parameters (polar W×H, packing routine, frame size). v1 ships only the owner's model(s).
- `ui` — egui app; talks to `device` and job queue via channels.

## 8. Protocol and format (decoded from vendor exe)

All multi-byte ASCII markers below are literal ASCII strings.

### 8.1 Control channel — TCP `192.168.4.1:20320`

- Connect (vendor: non-blocking, 100 ms `select` timeout, retry loop). On connect send hello: ASCII `C0EEB7C9BAA3C0EEBDF9E5B7` (24 bytes). (`FUN_00408920`)
- **Outgoing frame** (`FUN_00408a80`), payload length `n`:
  `"C0EEB7C9BAA3"` + `[n/323]` (raw byte) + `[(n/17)%19 + 'c']` + `[n%17 + 'b']` + payload + `"C0EEBDF9E5B7"`. Total `n+27`.
- **Incoming frame** (`FUN_00403e80`): same header/trailer; validity check `(b12*19 + b13)*17 + b14 == total_len + 0x6da`. Byte 15 = message type, data from byte 16, `data_len = total_len - 28`.
  - `'i'` — video list + status. Data = repeated `[len:u8][name:len bytes]`, followed by a 16-byte status block (list part = `data_len - 16`). Status block holds at least: device model index (0–20, table below), audio-version flag, brightness (high/medium/low), loop mode (single/list), playing/paused, clock/sleep flags, current-playing index. Exact byte offsets: see `docs/re/FUN_00403e80_control_rx.c` lines ~380–570 — **builder to pin down**.
  - `'r'` — device sends current Wi-Fi password (empty → default `123456789`); app may answer `'s'` + `[len(ssid)]` + ssid + password (vendor's Wi-Fi dialog).
  - `'v'` — vendor's "counterfeit" warning. Log and ignore.
- **Commands** (payload of an outgoing frame). Letter→button resolved from the MFC message map + dialog 102 labels:

  | Payload | Button | Group |
  |---|---|---|
  | `d` | Last one | Playing |
  | `e` | Play/Pause | Playing |
  | `c` | Next one | Playing |
  | `g` | Single loop | Playing |
  | `h` | List loop | Playing |
  | `m` | Brightness+ | Video |
  | `l` | Brightness− | Video |
  | `p` | CW adjust (rotate image alignment) | Video |
  | `q` | CCW adjust | Video |
  | `a` | On/Off (display power) | Device |
  | `j` | **Format Disk** (destructive) | Device |
  | `k` | **Clear Cache** (destructive?) | Device |
  | `'C' secs` | How long the picture plays, 5–30 s | Playing |
  | `'A' idx`, `'B' idx` | per-video actions from list columns 5/4 (likely delete / play) — confirm live | List |
  | `'b' v0 v1 v2 sub` | Clock: `sub=1` power-on display time, `v0..v2` = u24le seconds (h·3600+m·60+s); `sub=2` clock on(1)/off(0) in `v0`; `sub=3` needle white(1)/black(0); `sub=4` dial digital(0)/symbol(1)/constellation(2)/zodiac(3). `v1,v2`=0 for subs 2–4. Only sent when the device is a clock version (vendor flag `this+0x44d8`, from status). | Clock |
  | `'s' len ssid pwd` | Wi-Fi config | Device |

  Vendor "Disconnect/Connected" buttons are local-only (no device command) → HoloFan connects automatically.

Device model table (status byte): 0 45cm-F4, 1 65cm-F4, 2 85cm-F4, 3 85cm-F6, 4 115cm-F6, 5 56cm-F4, 6 18cm-F2, 7 52cm-F4, 8 30cm-F2, 9 100cm-F6, 10 80cm-F4, 11 14cm-ND, 12 42cm-F2, 13 32cm-F2, 14 70cm-F6, 15 28cm-F2, 16 14cm-SD, 17 65cm-HD, 18 10cm-SD, 19 10cm-ND, 20 60cm-F6, other "3D Circle".

### 8.2 Upload channel — new TCP connection, same host/port (`FUN_004050b0`, `FUN_00404db0`)

1. Send ASCII `B2DDDDEDC0EEBDF9E5B7` (20 bytes).
2. Send header frame (`FUN_00408b70`), payload = bare file name (e.g. `sunset.BIN`), `n` = its length:
   `"B2DDDDED"` + `[n/15]` + `[(n/3)%5 + 'j']` + `[n%15%3 + 'c']` + name + `"C0EEBDF9E5B7"`.
   Over the whole header frame compute **key**: `c[k]` (k=0..7, u8 wrapping) = count of bytes with bit `0x80>>k` set;
   `key = (c1*13 + (c3|0x5A)*31 + c7 + (c5|0xC3)*79 + c0*11 + c2*21 + (c4|0xA5)*53 + c6 + c5 + c4 + c3 + 0x8089A2) | ((c7*256 + c6) * 0x8000)` (u32 wrapping; C precedence: `+` before `|`).
3. Receive reply (≤1460 bytes) (`FUN_00404cd0`): `"B2DDDDED"` + 3 len chars (must decode to 0x1A6) + 5 bytes + `"C0EEBDF9E5B7"`. Byte 11 = `s`:
   - `s == 0` → result = byte 12: `0` ok, `1` SD card error, `2` other device uploading, `4` "All rights reserved" (refused).
   - `s != 0` → `s & 0x7F` must be ≤ 0x3F; bytes 12..15 big-endian must equal **key** → ok, else "Illegal device".
   - no reply → network error.
4. Stream the file raw in 245 760-byte (`0x3C000`) chunks, handling partial `send`s.
5. Send `B2DDDDEDC0EEBDF9E5B7` again; close.
6. If a same-stem `.mp3` exists, repeat 1–5 for it (vendor uploads BIN then MP3).

### 8.3 Video → `.BIN` (`FUN_00405dc0`)

Per video:
- Circle (center `cx,cy`, radius `r`, source pixels) = owner's selection (vendor derives it from the drawn rectangle × display scale, `DAT_0071264c…64`).
- Gamma LUT, 3 choices: (0) `lut[i] = i·(i+1)² >> 16`, (1) `lut[i] = i·(i+1) >> 8`, (2) `lut[i] = i·(i+1) >> 7` for `i<181`, else 255. Exact formulas in decompile lines ~155–185.
- Frame decimation to **12 fps**: `step = (src_fps-12)/12`; accumulator — process a frame when `acc ≤ 1` (then `acc += step`), else skip and `acc -= 1`.
- Per kept frame: `cvLinearPolar(src → dst W×H, center (cx,cy), maxRadius r, flags=2)`; `BGR→RGB`; LUT on each channel; **model-specific packing/masking** (decompile lines ~406–1246, branches on model byte at `this+0x3dc8`, row-offset table at `this+0x1dc8`) into a frame buffer of `frame_size` bytes; append to `.BIN`. No file header observed.
- Audio: `ffmpeg -i <src> -f mp3 -y -vn <stem>.mp3`.
- Per-model `W`, `H`, offset table, `frame_size` are set where the device type is selected — **function not yet located; builder must find it** (search writes to `+0x3dc8/0x3dcc/0x3dd0/0x3e04`).

### 8.4 File names

Vendor sends the bare name as the upload header and lists names back. Max length and allowed charset unknown; list parsing treats name length as signed `char` and filters `' + , . ; = [ ]'`. HoloFan: ASCII letters/digits/`_-`, ≤ 30 chars before `.BIN` — **builder's call, verify on device**.

## 9. Owner answers

- **Q1 → 42 cm fan, model index 12 `42cm-F2(16.5 inch)`.** v1 ports only the model-12 packing branch.
- **Q2 → fan is next to the PC and reachable.** Unknowns in §11 are resolved by live experiments.

**Live confirmation (2026-12-02):** sending the hello to `192.168.4.1:20320` returned a valid `'i'` frame (length check passed): names `B-LOGO`, `BAILALIN`, `CINTHIA`, `JOAO` (uppercase, no extension), status block `00 0c 00 01 00 01 01 01 00 00 00 00 00 00 00 00` → byte 1 = model `0x0c` (12). Remaining status bytes to map live.

## 9a. Calls made by the designer (owner may override)

- **Model when disconnected:** conversion needs the model. Use the model from the current connection; else the last connected model (persisted); else ask the user to pick. Upload compares against the live model and re-encodes if it differs. Lead for model setup: `FUN_00402b60` (called from `FUN_00403e80` on model change).
- **"Identical" (G3):** "looks the same on the fan", not byte-exact. Packing stage is tested byte-exact by feeding it the same polar frame the vendor produced; decode/polar stages allow a small per-pixel tolerance (vendor uses OpenCV 3.1's ffmpeg; we use ffmpeg.exe).
- **Upload confirmation:** vendor has no post-data ack. HoloFan reports success only after the name appears in the next `'i'` list (with timeout); otherwise shows "upload not confirmed" with a manual delete action. No automatic deletion.
- **Name collision:** if the name is already on the fan, auto-append `_2`, `_3`… (never overwrite; overwrite behavior on device unknown and could hit a playing file).
- **MP3:** like vendor: extract only if the source has an audio track; upload it if produced. Silent clips skip it without error.

## 10. Verification

- `proto`: unit tests with hand-built byte vectors for both length encodings, key hash, reply parsing, list parsing.
- Fake device: small TCP server in tests that speaks §8.1/8.2; drives `device` end to end (connect, list, upload, busy, illegal-device).
- `encode` golden test: run vendor app on a sample clip → its `.BIN`; HoloFan with the same circle must match byte-for-byte (or document any tolerated difference from polar interpolation). Circle values can be read from the vendor process while it runs.
- Final: owner uploads 2–3 real videos to the fan and confirms look, speed, sound.

## 11. Left to the builder

- Exact status-block byte offsets (incl. clock-version flag, playing index), `'A'`/`'B'` meanings — resolve from `docs/re/` and live on the fan. Never send `j` (Format) or `k` (Clear Cache) during experiments.
- Per-model packing port and its location in the exe.
- Threading/channel layout, crate choices (egui/eframe, image scaling), error message wording, temp-file handling, logging.
