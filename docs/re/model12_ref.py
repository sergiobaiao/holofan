"""Reference model-12 (42cm-F2) frame packer, transcribed from vendor FUN_00405dc0.
Input: polar image AFTER cvLinearPolar + BGR2RGB + gamma LUT: 512 rows (angle) x 112 px (radius) x 3 (R,G,B),
row-major, 336 bytes/row. Output: one 129024-byte (0x1F800) frame as written to the .BIN.
Verified byte-exact against an emulation of the vendor x86 code (model12_emu.py)."""
W, H, ROW_IN, ROW_OUT, FRAME_SIZE = 112, 512, 336, 252, 0x1F800
PLANE = {7: 0, 6: 42, 5: 84, 4: 126, 3: 168, 2: 210}  # bit -> byte offset inside a 252-byte row


def zero_center(p):  # in place; vendor 0x40679b..0x407358 (generic branch)
    for i in range(H):
        o = i * ROW_IN
        for px, keep in ((0, i % 24 == 0), (1, i % 6 == 0), (2, i % 3 == 0), (3, i % 2 == 1), (4, i % 12 != 0)):
            if not keep:
                p[o + 3 * px:o + 3 * px + 3] = b"\0\0\0"


def _ilv(odd, even):  # 4-bit odd/even -> byte, odd nibble on odd bit positions
    return sum((((odd >> t) & 1) << (2 * t + 1)) | (((even >> t) & 1) << (2 * t)) for t in range(4))


def pack(polar):
    p = bytearray(polar); zero_center(p)
    out = bytearray(FRAME_SIZE)
    for i in range(H):
        base = FRAME_SIZE - ROW_OUT * (i + 1)          # row 0 is written LAST in the file
        r = p[i * ROW_IN:(i + 1) * ROW_IN]
        for g in range(14):
            for k in range(3):
                s = r[24 * g + 8 * k:24 * g + 8 * k + 8]  # 8 consecutive bytes (R,G,B,R,G,B,R,G...)
                d = base + 41 - 3 * g - k
                for b, po in PLANE.items():
                    out[d + po] = sum(((s[t] >> b) & 1) << t for t in range(8))
    for c in range(0, FRAME_SIZE, 42):                  # 3072 chunks of 42 bytes; swizzle bytes 2..41
        for o in range(c + 2, c + 42, 4):
            a, b, cc, d = out[o:o + 4]
            out[o:o + 4] = bytes((_ilv(a >> 4, cc >> 4), _ilv(a & 15, cc & 15), _ilv(b >> 4, d >> 4), _ilv(b & 15, d & 15)))
    return bytes(out)


if __name__ == "__main__":
    import random, sys, os
    sys.path.insert(0, os.path.dirname(__file__))
    import model12_emu as emu
    random.seed(7)
    mem = cpu = pol = None
    for n in range(2):  # two consecutive frames share vendor state (this+0x3e08)
        src = bytes(random.choice((0, 255, random.randrange(256))) for _ in range(W * H * 3))
        got, _, _, mem, cpu, pol = emu.frame(src, mem, cpu, pol)
        assert got == pack(src), f"frame {n} mismatch"
    print("ok: reference == vendor emulation (2 frames)")
