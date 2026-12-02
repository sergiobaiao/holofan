# Minimal x86-32 interpreter (capstone-decoded) for the vendor's per-frame packing code.
# Emulates 0x40679b (after gamma, model dispatch) .. 0x4087fa (CFile::Write) of FUN_00405dc0.
import pefile, capstone, random, sys
from capstone import x86

EXE = r"D:\3d screen\Windows App V13.0\@Windows app(V13.0).exe"
pe = pefile.PE(EXE)
img = bytearray(pe.get_memory_mapped_image())  # base 0x400000
BASE = 0x400000
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True

class Mem:
    def __init__(s): s.regions = []
    def add(s, addr, size): b = bytearray(size); s.regions.append((addr, size, b)); return b
    def find(s, a):
        for (ad, sz, b) in s.regions:
            if ad <= a < ad + sz: return b, a - ad
        raise KeyError(hex(a))
    def r(s, a, n):
        b, o = s.find(a); return int.from_bytes(b[o:o+n], 'little')
    def w(s, a, n, v):
        b, o = s.find(a); b[o:o+n] = (v & ((1 << (8*n)) - 1)).to_bytes(n, 'little')

R32 = {x86.X86_REG_EAX:'eax', x86.X86_REG_EBX:'ebx', x86.X86_REG_ECX:'ecx', x86.X86_REG_EDX:'edx',
       x86.X86_REG_ESI:'esi', x86.X86_REG_EDI:'edi', x86.X86_REG_EBP:'ebp', x86.X86_REG_ESP:'esp'}
SUB = {}
for full, lo, hi, w16 in (('eax','AL','AH','AX'),('ebx','BL','BH','BX'),('ecx','CL','CH','CX'),('edx','DL','DH','DX')):
    SUB[getattr(x86, 'X86_REG_'+lo)] = (full, 0, 8); SUB[getattr(x86, 'X86_REG_'+hi)] = (full, 8, 8)
    SUB[getattr(x86, 'X86_REG_'+w16)] = (full, 0, 16)
for full, w16 in (('esi','SI'),('edi','DI'),('ebp','BP')):
    SUB[getattr(x86, 'X86_REG_'+w16)] = (full, 0, 16)

class CPU:
    def __init__(s, mem):
        s.m = mem; s.r = dict(eax=0, ebx=0, ecx=0, edx=0, esi=0, edi=0, ebp=0, esp=0)
        s.zf = s.sf = s.cf = s.of = 0; s.cache = {}
    def greg(s, reg):
        if reg in R32: return s.r[R32[reg]]
        f, sh, n = SUB[reg]; return (s.r[f] >> sh) & ((1 << n) - 1)
    def sreg(s, reg, v):
        if reg in R32: s.r[R32[reg]] = v & 0xffffffff; return
        f, sh, n = SUB[reg]; mask = ((1 << n) - 1) << sh
        s.r[f] = (s.r[f] & ~mask & 0xffffffff) | ((v << sh) & mask)
    def ea(s, op):
        m = op.mem; a = m.disp
        if m.base: a += s.greg(m.base)
        if m.index: a += s.greg(m.index) * m.scale
        return a & 0xffffffff
    def get(s, op):
        if op.type == x86.X86_OP_REG: return s.greg(op.reg)
        if op.type == x86.X86_OP_IMM: return op.imm & ((1 << (8*op.size)) - 1)
        return s.m.r(s.ea(op), op.size)
    def put(s, op, v):
        if op.type == x86.X86_OP_REG: s.sreg(op.reg, v)
        else: s.m.w(s.ea(op), op.size, v)
    def szf(s, v, n):
        bits = 8*n; v &= (1 << bits) - 1; s.zf = int(v == 0); s.sf = (v >> (bits-1)) & 1; return v
    def decode(s, pc):
        i = s.cache.get(pc)
        if i is None:
            i = next(md.disasm(bytes(img[pc-BASE:pc-BASE+16]), pc)); s.cache[pc] = i
        return i
    def run(s, pc, stop, hooks):
        n = 0
        while pc != stop:
            n += 1
            if pc in hooks:
                pc = hooks[pc](s); continue
            i = s.decode(pc); nxt = pc + i.size; mn = i.mnemonic; ops = i.operands
            if mn == 'mov' or mn == 'movzx':
                s.put(ops[0], s.get(ops[1]))
            elif mn == 'lea':
                s.put(ops[0], s.ea(ops[1]))
            elif mn in ('and', 'or', 'xor', 'test'):
                a, b = s.get(ops[0]), s.get(ops[1]); sz = ops[0].size
                if ops[1].type == x86.X86_OP_IMM: b = ops[1].imm & ((1 << (8*sz)) - 1)
                v = a & b if mn in ('and', 'test') else (a | b if mn == 'or' else a ^ b)
                v = s.szf(v, sz); s.cf = s.of = 0
                if mn != 'test': s.put(ops[0], v)
            elif mn in ('add', 'sub', 'cmp', 'sbb'):
                sz = ops[0].size; bits = 8*sz; M = (1 << bits) - 1
                a = s.get(ops[0]); b = ops[1].imm & M if ops[1].type == x86.X86_OP_IMM else s.get(ops[1])
                if mn == 'add':
                    r = a + b; s.cf = int(r > M); r &= M
                    s.of = int(((a ^ r) & (b ^ r)) >> (bits-1) & 1)
                else:
                    c = s.cf if mn == 'sbb' else 0
                    r = (a - b - c); s.cf = int(r < 0); r &= M
                    s.of = int(((a ^ b) & (a ^ r)) >> (bits-1) & 1)
                s.szf(r, sz)
                if mn != 'cmp': s.put(ops[0], r)
            elif mn in ('inc', 'dec'):
                sz = ops[0].size; bits = 8*sz; M = (1 << bits) - 1; a = s.get(ops[0])
                r = (a + (1 if mn == 'inc' else -1)) & M
                s.of = int((mn == 'inc' and a == M >> 1) or (mn == 'dec' and a == (M >> 1) + 1))
                s.szf(r, sz); s.put(ops[0], r)
            elif mn == 'neg':
                sz = ops[0].size; M = (1 << (8*sz)) - 1; a = s.get(ops[0]); r = (-a) & M
                s.cf = int(a != 0); s.of = int(a == (M >> 1) + 1); s.szf(r, sz); s.put(ops[0], r)
            elif mn in ('shl', 'shr', 'sar'):
                sz = ops[0].size; bits = 8*sz; M = (1 << bits) - 1; a = s.get(ops[0])
                c = (s.get(ops[1]) if len(ops) > 1 else 1) & 31
                if c:
                    if mn == 'shl': s.cf = (a >> (bits - c)) & 1; r = (a << c) & M
                    elif mn == 'shr': s.cf = (a >> (c-1)) & 1; r = a >> c
                    else:
                        sa = a - (1 << bits) if a >> (bits-1) else a; s.cf = (sa >> (c-1)) & 1; r = (sa >> c) & M
                    s.szf(r, sz); s.put(ops[0], r)
            elif mn == 'imul':
                if len(ops) == 2: a, b = s.get(ops[0]), s.get(ops[1])
                else: a, b = s.get(ops[1]), ops[2].imm
                sa = a - (1 << 32) if a >> 31 else a; sb = b - (1 << 32) if b >> 31 & 1 and b < (1 << 32) else b
                s.put(ops[0], (sa * sb) & 0xffffffff)
            elif mn == 'cmovne':
                if not s.zf: s.put(ops[0], s.get(ops[1]))
            elif mn == 'push':
                s.r['esp'] = (s.r['esp'] - 4) & 0xffffffff; s.m.w(s.r['esp'], 4, s.get(ops[0]))
            elif mn == 'nop':
                pass
            elif mn[0] == 'j':
                t = ops[0].imm
                take = {'jmp': True, 'je': s.zf, 'jne': not s.zf, 'jl': s.sf != s.of,
                        'jle': s.zf or s.sf != s.of, 'jg': not s.zf and s.sf == s.of,
                        'jge': s.sf == s.of, 'js': s.sf, 'jns': not s.sf,
                        'jbe': s.cf or s.zf, 'ja': not s.cf and not s.zf,
                        'jb': s.cf, 'jae': not s.cf}[mn]
                if take: nxt = t
            else:
                raise NotImplementedError(f"{pc:#x} {mn} {i.op_str}")
            pc = nxt
        return n

THIS = 0x10000000; STK = 0x20000000; EBP = STK + 0x8000; POLAR = 0x30000000
W, H = 112, 512

def model12_this(mem):
    t = mem.add(THIS, 0x4600)
    def d(off, v): t[off:off+4] = v.to_bytes(4, 'little')
    t[0x3dc8] = 12; t[0x3dc9] = 0
    for off, v in ((0x3dcc, 0x70), (0x3dd0, 0x200), (0x3dd4, 0xfc), (0x3dd8, 0xe), (0x3ddc, 0x29), (0x3de0, 0x2a),
                   (0x3de4, 0x2a), (0x3de8, 0x54), (0x3dec, 0x7e), (0x3df0, 0xa8), (0x3df4, 0xd2), (0x3df8, 0xfc),
                   (0x3dfc, 0x126), (0x3e00, 0x2a000), (0x3e04, 0x1f800), (0x3e08, 0), (0x3e0c, 0)):
        d(off, v)
    for i in range(H): d(0x1dc8 + 4*i, (0xfc*i // 3) * 4)
    return t

def setup():
    mem = Mem(); model12_this(mem)
    mem.add(STK, 0x10000)
    mem.add(0x512648, 0x200000)   # DAT_00512648 .. DAT_00612648 + 1 MB (0x712648)
    pol = mem.add(POLAR, W*H*3)
    cpu = CPU(mem)
    cpu.r.update(ebp=EBP, esp=EBP - 0x800, esi=THIS, eax=H)
    mem.w(EBP - 0x514, 4, POLAR)   # local_518 = dst IplImage.imageData
    mem.w(EBP - 0x570, 4, THIS)    # local_574 = this
    return mem, cpu, pol

def memcpy_hook(cpu):
    esp = cpu.r['esp']; m = cpu.m
    dst, src, n = m.r(esp, 4), m.r(esp+4, 4), m.r(esp+8, 4)
    for k in range(n): m.w(dst+k, 1, m.r(src+k, 1))
    return 0x40736e

def frame(polar_bytes, mem=None, cpu=None, pol=None):
    """Run vendor code on one gamma'd RGB polar image (bytes, len W*H*3). Returns FRAME_SIZE bytes."""
    if mem is None: mem, cpu, pol = setup()
    pol[:] = polar_bytes
    cpu.r.update(esi=THIS, eax=H, ebp=EBP, esp=EBP - 0x800)
    n = cpu.run(0x40679b, 0x4087fa, {0x407369: memcpy_hook})
    out, o = mem.find(0x612648)
    return bytes(out[o:o+0x1f800]), n, bytes(pol), mem, cpu, pol

if __name__ == "__main__":
    random.seed(1)
    src = bytes(random.randrange(256) for _ in range(W*H*3))
    out, n, pol_after, *_ = frame(src)
    print('instr', n, 'out len', len(out))
    open(sys.argv[1] if len(sys.argv) > 1 else 'emu_out.bin', 'wb').write(src + pol_after + out)
