"""Regenerate pack12_in_{0,1}.bin / pack12_out_{0,1}.bin by running the vendor's own packing code
(docs/re/model12_emu.py, needs capstone + pefile + the vendor exe) on 2 seeded polar frames.
Input layout (model12.md §3): 512 rows x 112 px x RGB, 336 bytes/row. Frames run in order through one
emulator state, like consecutive video frames. ~18 s/frame.  Run: python tests/fixtures/make_pack12.py"""
import os, random, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "docs", "re"))
import model12_emu as emu

random.seed(12)
mem = cpu = pol = None
for n in range(2):
    src = bytes(random.choice((0, 255, random.randrange(256))) for _ in range(emu.W * emu.H * 3))
    out, _, _, mem, cpu, pol = emu.frame(src, mem, cpu, pol)
    open(os.path.join(HERE, f"pack12_in_{n}.bin"), "wb").write(src)
    open(os.path.join(HERE, f"pack12_out_{n}.bin"), "wb").write(out)
    print("frame", n, "ok")
