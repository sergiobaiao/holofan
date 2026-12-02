# HoloFan — status and handoff

Last updated: 2026-12-02. Plan: `docs/superpowers/plans/2026-12-02-holofan.md` (Tasks 1–11).

## Done (each task implemented, independently reviewed, review findings fixed)

| Task | What | Notes |
|---|---|---|
| 1–2 | `proto.rs` framing, upload key, reply/list parsing, commands | vectors from the real fan capture |
| 3 | `device.rs` control thread, reconnect, `refresh()`; `tests/fake_fan.rs` | fake behaves like the real fan (list only after hello) |
| 4 | Reverse-engineered model-12 conversion | `docs/re/model12.md`; packing byte-exact vs vendor x86 code (emulated) |
| 5 | `upload_file` | vendor error texts; file opened before connecting |
| 6 | Encoder: probe, polar map, LUTs, decimation, model-12 packing | sample.mp4 → 49 frames = 6,322,176 B |
| 7 | Job queue: convert → upload BIN → MP3 → confirm via list refresh | temp dir cleared per job; panic-safe |
| 8 | Main window (egui) | delete re-resolves by name; Send only when model == 12 |
| 9 | Settings pane: picture, device, Wi-Fi, Format/Clear-Cache confirms | masked password; modal blocks pane |
| 10A | Live mapping on the real fan | see findings below |

## Live findings (2026-12-02, owner's fan)

- Converted test pattern (`tests/fixtures/orient.mp4`) plays **upright with correct colours** → conversion pipeline verified on the device.
- Fan stores **8-char names** (`HOLOFAN_TEST` → `HOLOFAN_`); list is alphabetical.
- Fan sends the `'i'` list only after a hello — never pushes. Confirmation uses reconnect (`Device::refresh`).
- `raw[0]` = current video index, 0-based (observed: 3 while the 4th video played). `raw[1]` = model (12). `raw[6]` is not a reliable playing flag.
- Vendor list columns: "Play" → `B`+idx, "Delete" → `A`+idx. Vendor never sends Play/Delete for the playing row.
- **Open:** `B`+idx sent by HoloFan had no visible effect, while the vendor app's Play worked. Not yet explained — check during acceptance (compare bytes with the vendor; maybe timing or connection state).
- Sending `a` (display on/off) twice left the fan stopped; owner power-cycled it. Avoid `a` in experiments.
- Owner's fan has a clock face (`raw[7]` = 1 in all samples → `is_clock`, inferred).
- During testing the owner deleted 3 of their own videos via the vendor app (intentional). No HoloFan command deleted anything.

## Landed, not yet reviewed

**Task 10 part B** (commit 976bc6a, code only, no device writes): `Status.current` (raw[0]) / `is_clock` (raw[7]), `playing` removed; playing row marked "▶ Playing" with Play/Delete disabled; loop radio follows `status.list_loop`; names ≤ 8 chars (`ABCDEF_2`, `ABCDE_10`), case-insensitive confirmation; Clock settings group. Checked by `cargo test` only — GUI not run.

## Next

1. Review Task 10B (spec + quality), fix findings.
2. **Task 11 — release:** `build-release.ps1` (`cargo build --release`, copy `holofan.exe` + `ffmpeg.exe` into `dist\`), `#![windows_subsystem = "windows"]` for release, 5-line README.
3. **Acceptance with the owner** (needs owner OK for each device write): send 2–3 real videos from `dist\holofan.exe`; verify look/speed/sound; verify Play (`B`) and Delete (`A`) on a throwaway video only.
4. Final whole-branch review.

## Deferred minor items (from reviews)

- `UploadError::Cancelled` / `Reply(Ok|Other)` display the generic network text.
- Post-reply cancel path and split reply not unit-tested.
- `-map 0:v:0` vs files whose first video stream is cover art; rotation parse scans all stderr.
- NFD-decomposed accents become `_` in names.
- Uploading progress events per chunk could be throttled.
- Some tests hard-code the ffmpeg path via `set_var`.
- Queue temp dir keyed by job id only (ids are time-seeded).
- Status kept briefly after disconnect; preview-thread panic leaves `busy`; row index `as u8` wraps above 255.
- Settings note only expires while the pane is visible; `unreachable!()` arm in the confirm dialog.
- rfd file dialog blocks the UI thread while open.
- Fan's audio-version flag (`raw[2]`?) and display-power polarity (`raw[3]`) unmapped.
