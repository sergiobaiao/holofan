# Live mapping notes (owner's fan, model 12 / 42cm-F2) - 2026-12-02

Tool: `cargo run --example live -- [cmd <letter> | upload <file> <HOLOFAN_NAME> | A|B <HOLOFAN_NAME>]`.
Each run reconnects fresh (refresh) and prints the 16 raw status bytes before and after (1.5 s after send).
Times UTC. Raw = `raw[0..16]`; raw[8..16] were always 0.

## Raw before/after per command

| Time | Cmd | before | after |
|---|---|---|---|
| 14:01:14 | (none) | | `01 0c 00 01 00 01 00 01 00..` |
| 14:01:23 | `e` PlayPause | `01 0c 00 01 00 01 00 01` | `01 0c 00 01 00 01 01 01` |
| 14:01:24 | `e` | `.. 00 01 00 01 01 01` | `.. 00 01 00 01 00 01` |
| 14:01:26 | `g` SingleLoop | `01 0c 00 01 00 01 00 01` | `01 0c 00 01 00 00 00 01` |
| 14:01:28 | `h` ListLoop | `.. 00 01 00 00 00 01` | `.. 00 01 00 01 00 01` |
| 14:01:30 | `m` BrightUp (already high) | `.. 00 01 00 01 00 01` | unchanged |
| 14:01:31 | `l` BrightDown | `.. 00 01 00 01 00 01` | `01 0c 00 01 01 01 00 01` |
| 14:01:42 | `m` | `.. 00 01 01 01 00 01` | `.. 00 01 00 01 00 01` |
| 14:01:44 | `l` | `.. 00 01 00 01 00 01` | `.. 00 01 01 01 00 01` |
| 14:01:46 | `m` (restore) | `.. 00 01 01 01 00 01` | `.. 00 01 00 01 00 01` |
| 14:01:53 | `a` Power | `01 0c 00 01 00 01 00 01` | `00 0c 00 00 00 01 00 01` |
| 14:01:55 | `a` Power | `00 0c 00 00 00 01 00 01` | `00 0c 00 01 00 01 00 01` |
| 14:01:57 | `p` RotateCw | `00 0c 00 01 00 01 00 01` | unchanged |
| 14:01:59 | `q` RotateCcw | same | unchanged |
| 14:02:00 | `c` Next | same | unchanged (also after 3-12 s) |
| 14:02:02 | `d` Prev | same | unchanged |
| 14:02:15 | `c` Next (retry, polled 12 s) | same | unchanged; left as is (net: Next once more than Prev) |
| 14:02:40 | upload `HOLOFAN_TEST` | `00 0c 00 01 00 01 00 01` | list gains `HOLOFAN_`; `02 0c 00 01 00 01 00 01` |
| 14:03:28 | `B` idx 3 (HOLOFAN_) | `02 0c 00 01 00 01 00 01` | unchanged; list unchanged |

Earlier capture (design doc, before this session): `00 0c 00 01 00 01 01 01` = paused, list loop, high, b0=0.
Session start was `01 0c 00 01 00 01 00 01` (playing).

## Mapping

| Byte | Meaning | Status |
|---|---|---|
| raw[1] | model (12) | observed (constant) |
| raw[4] | brightness: 0 high, 1 medium (vendor: else low) | observed 0<->1 via `l`/`m`; `m` at 0 = no change. 2 not reached |
| raw[5] | loop: 1 list loop, 0 single loop | observed via `g`/`h` |
| raw[6] | 0 playing, 1 paused | observed via `e` |
| raw[3] | toggles 1<->0 with each `a` Power (1 at start and now). Vendor code: nonzero = "Sleeping" | observed toggle; polarity (display on/off) UNCONFIRMED - owner to say what the fan showed |
| raw[0] | vendor: current-playing list row (<100). Changed 1->0 on Power, 0->2 on upload; did NOT move on `c`/`d`/`B`. | UNCONFIRMED - not mapped to `current` |
| raw[7] | vendor: nonzero = clock version. Constant 1 in every sample, so not confirmable by variation. | UNCONFIRMED - `is_clock` NOT added |
| raw[2] | vendor: audio-version flag? constant 0 | UNCONFIRMED |
| `p`/`q` | no status change (expected; image alignment) | n/a |

## Name length
Uploaded `HOLOFAN_TEST` (12 chars); the fan lists it as `HOLOFAN_` (8 chars, FAT 8.3 truncation). List order is alphabetical:
`B-LOGO, BAILALIN, CINTHIA, HOLOFAN_, JOAO`. Consequence: the app's 30-char limit and `unique_name` collision logic and the
Queue's confirm-by-name (`list.contains(name)`) are wrong for names > 8 chars (confirmation timed out, "Upload not confirmed",
although the upload itself succeeded).

## A/B
`B` with HOLOFAN_'s freshly computed 0-based index (3): HOLOFAN_ stayed in the list, so `B` is NOT delete. Whether it plays
is unconfirmed (status bytes did not change); needs the owner to say what the fan shows. `A` not yet sent.
Index base 0 assumed: raw[0] took the value 0 with 4 videos, and the vendor uses raw[0] as a list-control row.

## Corrections after part A (controller + owner)
- raw[0] = current/playing index, 0-based: OBSERVED `03 0c 00 00 00 00 00 01` while HOLOFAN_ (list index 3) played.
- raw[6] is NOT a playing flag: session start (fan running) `00 0c 00 01 00 01 01 01`; after restart (running) `01 0c 00 00 00 01 00 01`. Contradicted -> `playing` removed.
- raw[5] (loop), raw[4] (brightness) still hold across these samples (0 = high everywhere; `03..` sample had single loop, owner-confirmed state not recorded - evidence is the g/h toggles).
- raw[7] = 1 in every sample; owner's fan has a clock face -> `is_clock = raw[7] != 0` (inferred, not varied).
- raw[3] toggles with Power (0 in the post-restart samples, 1 at part A start/end): meaning still unconfirmed.
- Names are 8 chars (FAT 8.3). Vendor: col 4 "Play" -> `B`, col 5 "Delete" -> `A`, never offered for the playing row.
- OPEN: our `B idx` sends had no visible effect, vendor Play did. Not debugged live.
