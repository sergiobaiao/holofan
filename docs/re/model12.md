# Model 12 (42cm-F2, "42-F2 (16.5 inch)") video conversion — RE notes

Target: `@Windows app(V13.0).exe` (sha256 `9a5476c4105b5afb7de244f6847b0bd08d0e87cbb8628a9a339c7be788f51d7e`,
x86 PE, MFC, OpenCV **3.1.0** DLLs `opencv_*310.dll`). Image base 0x400000, but **ASLR on**
(DllCharacteristics 0x8140 → DYNAMIC_BASE): at runtime a static `0x00XXXXXX` lives at `module_base + (0xXXXXXX - 0x400000)`.

Tags: **[obs]** = observed (function + address), **[emu]** = observed by executing the vendor's own machine code in
`model12_emu.py` (capstone-decoded x86 interpreter), **[inf]** = inferred.

Files in this dir: `FUN_00405dc0_decode_video.c` (decode loop), `FUN_00402b60_model_setup.c` (per-model constants),
`FUN_00402420_preview_circle.c`, `FUN_00402390_mouse_and_decode_button.c`, `model12_ref.py` (reference packer),
`model12_emu.py` (emulator of vendor code 0x40679b–0x4087fa).

## 1. Constants (model setup `FUN_00402b60`, `case 0xc`) [obs]

| field | value | meaning |
|---|---|---|
| `+0x3dc8` | 12 | model byte (set from "Select device type" dialog 0x97 button 0x456 "42-F2 (16.5 inch)" → handler 0x40ac00 `mov byte [ecx+0xd0],0xc`; or overwritten by fan status in `FUN_00403e80` l.409) |
| `+0x3dc9` | **0** | "8-bit planes" flag: 0 → only bit-planes 7..2 are written (6-bit colour). Only ever written by `FUN_00402b60` [obs: full-text scan for disp 0x3dc9] |
| `+0x3dcc` | **W = 112** (0x70) | polar image width = radial samples (LEDs per blade) |
| `+0x3dd0` | **H = 512** (0x200) | polar image height = angular steps per revolution |
| `+0x3dd4` | 252 (0xfc) | output bytes per angular row |
| `+0x3dd8` | 14 | 24-byte groups per input row (14×24 = 336 = 112×3) |
| `+0x3ddc` | 41 (0x29) | base offset inside output row |
| `+0x3de0` | 42 (0x2a) | bytes per bit-plane (252 / 6) [inf: = 42-byte chunk size of the §4c swizzle] |
| `+0x3de4..+0x3dfc` | 42, 84, 126, 168, 210, 252, 294 | plane offsets for bits 6,5,4,3,2,1,0 (bit 7 → offset 0). Bits 1,0 (252/294) unused because `+0x3dc9 == 0` |
| `+0x3e00` | 0x2A000 = 172032 | memcpy size = W×H×3 (polar RGB image) |
| `+0x3e04` | **FRAME_SIZE = 0x1F800 = 129024** | bytes written per frame (= 512 × 252) |
| `+0x3e08` / `+0x3e0c` | 0 / 0 | running write offset / per-frame extra shift (0 for model 12) |
| `+0x3e10` | 12.0f (0x41400000) | target output fps |
| `+0x1dc8[i]` | `((252*i)/3)*4` = **336·i**, i = 0..511 | row-offset table = byte offset of polar row i (only used by the centre-zeroing step) |

`FUN_00405dc0` calls `FUN_00402b60` first thing (0x405df6) [obs], so these are re-initialised on every decode.

## 2. Pipeline per decode (FUN_00405dc0) [obs unless noted]

1. File dialog → `Input_Decode_File_Name` dialog (0x99): file name + mode button.
   Buttons → `this+0xd8` of the dialog: **Colorful (0x42b) = 0, Common (0x437) = 1, Highlight (0x44e) = 2**
   (handlers 0x401180/0x4011c0/0x401200, writes at 0x4011ad/0x4011ed/0x40122d).
2. Gamma LUT `this+0x1cc8[256]` (asm 0x405f82–0x40600c), j = 0..255, result truncated to a byte:
   - Colorful: `lut[j] = (j*(j+1)*(j+1)) >> 16`
   - **Common: `lut[j] = (j*(j+1)) >> 8`**
   - Highlight: `lut[j] = j <= 180 ? (j*(j+1)) >> 7 : 255`  (also the start-up default, `FUN_00401e50`)
3. Output paths: `<folder>\<name>.BIN` (CFile, flags 0x1002) and `<folder>\<name>.mp3` produced by writing
   `Creat_Mp3_File.bat` = `ffmpeg -i "<src> " -f mp3 -y -vn  "<folder>/<name>.mp3"` (backslashes → `/`) and `system()`-ing it.
   Note the odd space before the closing quote of the input path (string `" \" -f mp3 -y -vn  \""` at l.247).
4. Preview loop (state `this+0x1cc4 == 1`): reads frames with `cv::VideoCapture`, each time
   `fps = (float)cap.get(CAP_PROP_FPS)`; `this+0x3e18 = ratio = (fps - 12.0f) / 12.0f` (float32); `FUN_00402420` draws circle.
   Loops the video until the user presses "Start decoding" (state 2).
5. On state 2: `dst = Mat::zeros(Size(W=112, H=512), CV_8UC3)` (0x406401–0x406420; import
   `?zeros@Mat@cv@@SA?AVMatExpr@2@V?$Size_@H@2@H@Z`, Size.width = `+0x3dcc`). Allocated **once**, reused for all frames.
   Circle → video coords (asm 0x40645d–0x4064b8, float32 multiply, `cvttss2si` truncation toward 0):
   ```
   scale = DAT_0071264c (float)
   cx_v = this+0x44cc = (int)((float)(DAT_0071265c - DAT_00712654) * scale)
   cy_v = this+0x44d0 = (int)((float)(DAT_00712658 - DAT_00712650) * scale)
   r_v  = this+0x44d4 = (int)((float)DAT_00712664 * scale)
   ```
   Video re-opened from frame 0 (second `VideoCapture`), `acc = this+0x3e1c = 0.0f`.
6. Per decoded frame (0x4064d3 loop):
   - **Decimation** (0x40651a): `if (acc > 1.0f) { acc -= 1.0f; skip; } else { process; acc += ratio; }`
     (float32). 30 fps → kept set {0} ∪ {n : n mod 5 ∈ {2,4}} (0,2,4,7,9,12,14,…) → 12 fps. fps ≤ 12 → every frame kept, never duplicated.
   - `cvLinearPolar(src_frame_BGR, dst, center=(float)cx_v,(float)cy_v, maxRadius=(double)r_v, flags=2)` (0x406614–0x406674).
     flags = 2 = `INTER_CUBIC`, **no** `CV_WARP_FILL_OUTLIERS` (8), no inverse map.
   - `cv::cvtColor(dst, dst, 4 /*COLOR_BGR2RGB*/)` in place (0x4066c5–0x4066db).
   - Gamma: every byte of dst `= lut[byte]` (0x4066e8–0x406766).
   - Centre zeroing + packing + swizzle (§4) → `CFile::Write(DAT_00612648, 129024)` (0x4087e9–0x4087fa).
7. End of video → `CFile::Close`, "Finished.". **No header, no footer, no per-frame marker** — the .BIN is exactly
   `n_frames × 129024` bytes [obs: only `CFile::Write` in the loop is 0x4087fa; Open at l.235, Close at l.329].

### cvLinearPolar semantics (OpenCV 3.1 `imgwarp.cpp`) [inf — from OpenCV source, not disassembled here]
```
for phi in 0..H-1 (dst row), rho in 0..W-1 (dst col):
    a = phi * 2*pi / H ;  rr = maxRadius * rho / W          # doubles
    mapx[phi][rho] = (float)(rr*cos(a) + cx_v)
    mapy[phi][rho] = (float)(rr*sin(a) + cy_v)
cvRemap(src, dst, mapx, mapy, flags & INTER_MAX = INTER_CUBIC,
        border = (flags & CV_WARP_FILL_OUTLIERS) ? BORDER_CONSTANT : BORDER_TRANSPARENT)
```
So dst row = angle (0 = +x/right, increasing clockwise on screen since y points down), dst col = radius (0 = centre).
BORDER_TRANSPARENT leaves dst pixels unchanged where the source is out of range; dst starts all-zero and the
same pixels are out of range every frame, and lut[0]=0, so they stay **black** [inf].

## 3. Input to the packer

`P` = dst after polar + BGR2RGB + gamma: 512 rows × 112 px × (R,G,B), 336 bytes/row, continuous
(`local_518` = `IplImage(dst).imageData`, IplImage copy at 0x406600 puts imageData at EBP-0x514) [obs].

## 4. Packing (model 12) — exact [emu: `model12_ref.py` == vendor code, byte-exact, 2 consecutive random frames]

```
# 4a. centre zeroing, in place on P (vendor 0x40679b–0x407358, "generic" branch: model not in {3,4,9,14,20})
for i in 0..511:                       # polar row
    px0 zeroed unless i % 24 == 0
    px1 zeroed unless i % 6  == 0
    px2 zeroed unless i % 3  == 0
    px3 zeroed if     i % 2  == 0      # kept on ODD rows (vendor quirk, verified)
    px4 zeroed if     i % 12 == 0
    ("zeroed" = all 3 bytes R,G,B of P[i*336 + 3*px .. +2] = 0)

# 4b. bit-plane transpose (vendor 0x407373–0x4077a6)
out = byte[129024]
for i in 0..511:
    base = 129024 - 252*(i+1)          # polar row 0 -> LAST 252 bytes of the frame; row 511 -> first
    for g in 0..13:
        for k in 0..2:
            s = P[i*336 + 24*g + 8*k .. +7]     # 8 consecutive bytes (channel-interleaved R,G,B,R,...)
            d = base + 41 - 3*g - k             # 0..41 within the row, reversed
            for (bit, off) in [(7,0),(6,42),(5,84),(4,126),(3,168),(2,210)]:
                out[d + off] = sum( ((s[t] >> bit) & 1) << t  for t in 0..7 )   # s[0] -> LSB
    # every byte of the 252-byte row is written; no stale data

# 4c. model-12 nibble interleave (vendor 0x407a77 block, `CVar10 == 0xc`, 512*6 = 3072 iterations)
for c in 0, 42, 84, ..., 129024-42:    # every 42-byte plane chunk
    bytes c+0, c+1 unchanged
    for o in c+2, c+6, ..., c+38:      # 10 little 4-byte words
        a,b,cc,d = out[o..o+3]
        out[o+0] = ilv(a>>4,  cc>>4)
        out[o+1] = ilv(a&15,  cc&15)
        out[o+2] = ilv(b>>4,  d>>4)
        out[o+3] = ilv(b&15,  d&15)
    where ilv(hi, lo) = byte with bit(2t+1) = bit t of hi, bit(2t) = bit t of lo, t = 0..3
```
Per-frame state: `+0x3e08` ends every frame at 0 (512×252 = FRAME_SIZE, `+0x3e0c` = 0), so every frame has the
identical layout [emu]. Byte order: there are no multi-byte values; everything is single bytes as above.
Physical meaning [inf]: 252 bytes per angular step = 6 colour bit-planes × 42 bytes = 6 × 336 bits = 6 × (112 LEDs × RGB).

### model12_emu.py usage
`frame(polar_bytes, mem=None, cpu=None, pol=None) -> (out, n_instr, pol_after, mem, cpu, pol)`.
`polar_bytes`: 172032 bytes in the §3 layout. `out`: one 129024-byte frame as written to the .BIN; `pol_after`:
P after centre zeroing. Pass `mem, cpu, pol` back in to run consecutive frames on one vendor state. ~18 s/frame.
Reads machine code from `D:\3d screen\Windows App V13.0\@Windows app(V13.0).exe` (constant `EXE`).
The `this` constants (§1) are hard-coded in `model12_this()` from the decompile, not produced by emulating `FUN_00402b60`.
`tests/fixtures/make_pack12.py` uses it to build the Rust packer's golden fixtures.

## 5. Audio-version / status flags

Packing depends only on `+0x3dc8` (model) and `+0x3dc9` (set only by `FUN_00402b60`) plus the per-model constants;
no "audio version" or other status flag is read anywhere in `FUN_00405dc0`'s conversion path [obs: field scan].
The mp3 is a separate file regardless of device [obs]. Whether an audio-version fan *expects* something else on
upload is outside conversion (see upload RE).

## 6. Golden-fixture recipe (Step 3 — for the controller)

Fan not needed: with no connection nothing overrides the model byte.

1. Start `@Windows app(V13.0).exe`. In "Please select the device type" click **42-F2 (16.5 inch)** (→ model 12).
2. Click **Decode Video** (control 1000) → pick `tests/fixtures/sample.mp4` → in the name dialog type `sample_vendor`,
   click **Common** (mode 1). The preview window opens with the default circle.
3. Do **not** touch the preview (any click moves the centre, wheel changes radius by ±5, min 90, max r_max).
   Default circle (§ FUN_00402420): 640×480 is 4:3; if the picture control is wider than 4:3 → pillarbox branch:
   `r = Hc>>1, cx = Wc>>1, cy = Hc>>1, x0 = (Wc - dw)>>1, y0 = 0, scale = 480/Hc`, i.e. video-space
   ≈ centre (320, 240), r ≈ 240 (exact values depend on the control size/DPI → read them).
4. Click **Start decoding**, wait for "Finished.". Output: `sample_vendor.BIN` (+ `sample_vendor.mp3`) in the video's folder.
5. Read the globals **while the app is still running** (after "Finished." they are unchanged unless you touch the preview).
   ASLR: base = module base of the exe. Offsets from base: scale `0x31264C` (float32), y0 `0x312650`, x0 `0x312654`,
   cy `0x312658`, cx `0x31265C`, r_max `0x312660`, r `0x312664` (int32). Untested snippet (Python, same user, read-only):
   ```python
   import ctypes, ctypes.wintypes as w, struct, subprocess
   pid = int(subprocess.check_output('powershell -c "(Get-Process | ? {$_.Path -like \'*Windows app(V13.0).exe\'}).Id"', shell=True))
   k = ctypes.windll.kernel32; psapi = ctypes.windll.psapi
   h = k.OpenProcess(0x0410, False, pid)                      # QUERY_INFORMATION | VM_READ
   mods = (w.HMODULE * 1)(); n = w.DWORD(); psapi.EnumProcessModules(h, mods, ctypes.sizeof(mods), ctypes.byref(n))
   base = mods[0]; buf = ctypes.create_string_buffer(28); got = ctypes.c_size_t()
   k.ReadProcessMemory(h, ctypes.c_void_p(base + 0x31264C), buf, 28, ctypes.byref(got))
   scale, y0, x0, cy, cx, rmax, r = struct.unpack('<f6i', buf.raw)
   f = lambda v: struct.unpack('<f', struct.pack('<f', v))[0]
   print(dict(cx=int(f(f(cx - x0) * scale)), cy=int(f(f(cy - y0) * scale)), r=int(f(f(r) * scale)), mode="Common"))
   ```
   (int() truncates toward zero like `cvttss2si`.) Write those three ints to `tests/fixtures/sample_vendor.json`.
   Alternative: in x32dbg break at 0x4064be (rebased) after "Start decoding" and read `[esi+0x44cc/0x44d0/0x44d4]`.
6. Check (Step 4): `size(sample_vendor.BIN) % 129024 == 0`. Expected for `sample.mp4` (120 frames, 30 fps):
   **49 frames = 6,322,176 bytes** (float32 simulation of §2.6), assuming OpenCV reports fps = 30 and decodes all 120 frames.

## 7. sample.mp4 fixture

`tests/fixtures/sample.mp4`: 4.0 s, 640×480, 30 fps (120 frames), H.264 High yuv420p, `testsrc2` pattern,
AAC mono 44.1 kHz 440 Hz sine, ~250 KB. Made with:
`ffmpeg -f lavfi -i testsrc2=size=640x480:rate=30 -f lavfi -i sine=frequency=440:sample_rate=44100 -t 4 -c:v libx264 -pix_fmt yuv420p -preset veryslow -crf 28 -c:a aac -b:a 64k -shortest sample.mp4`

## 8. Open unknowns

1. **cvLinearPolar/remap internals** [inf]: map formula, INTER_CUBIC weights, and BORDER_TRANSPARENT behaviour for
   pixels whose 4×4 cubic neighbourhood is *partly* outside the frame come from OpenCV 3.1 source, not from
   disassembling `opencv_imgproc310.dll`. Byte-exact match to the vendor .BIN needs a bit-exact reimplementation
   (OpenCV uses fixed-point `INTER_REMAP_COEF_BITS` tables for cubic) — compare against the golden fixture.
2. **Frame decoding**: vendor decodes through OpenCV 3.1's bundled FFmpeg (`opencv_ffmpeg310.dll`) → BGR via
   swscale; our decoder's YUV→RGB rounding may differ by ±1, which survives gamma. Expect near- not bit-exact
   matches on real video unless we use the same conversion.
3. Exact default circle for the fixture depends on the picture-control pixel size (DPI) — must be read (§6.5).
4. `fps` source: last `cap.get(CAP_PROP_FPS)` from the preview loop; for VFR files OpenCV's value may differ from ffprobe's.
5. Not decompiled: `FUN_004014b0` / `FUN_00401460` (called after `CFile::Close` at the end) — assumed Mat cleanup;
   they cannot write to the .BIN since its `CFile` is already closed [inf].
