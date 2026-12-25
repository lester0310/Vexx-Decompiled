#!/usr/bin/env python3
"""Suggest real names for unnamed GameCube functions (fn_XXXXXXXX) from the
unstripped PS2 Vexx build in tools/ref/vexx_ps2.

Passes, run to a fixed point: method tables (the PS2 build names its 449 tables;
a GC table is paired with the PS2 table that has the same known methods in the same
order), unique string references, call graph (callees and callers of matched pairs),
vtables referenced by matched functions, shared globals, and link order between
matched neighbours. Every pass also checks that code sizes agree.

Known names are the fixed points: an exact PS2 name, and also `CActor::SetMode` or a
GCC spelling when exactly one PS2 function fits.

Accuracy is measured each run by hiding known names and scoring them. Names that came
from this matcher (PS2 rows of names.tsv) are never scored, they would prove nothing; the method column of the output
says which pass produced each name. Review-only: writes a TSV, never edits
config/GJXP51/symbols.txt.

    python3 tools/names/match_ps2_gc_functions.py --output analysis-notes/runs/ps2-gc-function-matches.tsv
"""
import bisect, csv, multiprocessing, re, struct, collections, sys, argparse
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import mangle
ROOT = Path(__file__).resolve().parents[2]
UNK = re.compile(r'^fn_(0x)?[0-9A-Fa-f]{8}$')

# ---------------- binaries ----------------
class Image:
    def __init__(self, segs): self.segs = segs  # (vaddr, bytes)
    def read(self, addr, n):
        for va, b in self.segs:
            if va <= addr < va + len(b): return b[addr - va: addr - va + n]
        return None
    def cstr(self, addr):
        b = self.read(addr, 256)
        if not b: return None
        end = b.find(b'\0')
        if end < 4: return None
        s = b[:end]
        if all(32 <= c < 127 or c in (9, 10, 13) for c in s): return s.decode()
        return None

def load_dol(path):
    d = Path(path).read_bytes(); segs = []
    for i in range(18):
        off, addr, size = (struct.unpack_from('>I', d, o + 4 * i)[0] for o in (0, 0x48, 0x90))
        if size: segs.append((addr, d[off:off + size]))
    return Image(segs), d

def load_elf(path):
    d = Path(path).read_bytes()
    phoff, = struct.unpack_from('<I', d, 0x1c); phes, phn = struct.unpack_from('<HH', d, 0x2a)
    segs = []
    for i in range(phn):
        t, off, va, pa, fs, ms = struct.unpack_from('<IIIIII', d, phoff + i * phes)
        if t == 1 and fs: segs.append((va, d[off:off + fs]))
    img = Image(segs); img.gp = None
    shoff, = struct.unpack_from('<I', d, 0x20); es, n, sx = struct.unpack_from('<HHH', d, 0x2e)
    sh = [struct.unpack_from('<IIIIIIIIII', d, shoff + i * es) for i in range(n)]
    for s in sh:
        if s[1] == 2:  # SHT_SYMTAB
            strtab = sh[s[6]][4]
            for k in range(s[5] // 16):
                o, v = struct.unpack_from('<II', d, s[4] + k * 16)
                if d[strtab + o:strtab + o + 4] == b'_gp\0': img.gp = v
    return img

def sx16(v): return v - 0x10000 if v & 0x8000 else v

def scan_ppc(img, start, size):
    """Return (strings in order, call targets in order) for one PPC function."""
    hi = {}; strs = []; calls = []; refs = []
    code = img.read(start, size) or b''
    for k in range(0, len(code) - 3, 4):
        w, = struct.unpack_from('>I', code, k); op = w >> 26; pc = start + k
        rd, ra, imm = (w >> 21) & 31, (w >> 16) & 31, w & 0xffff
        if op == 15 and ra == 0: hi[rd] = imm << 16                       # lis
        elif op in (14, 24) and ra in hi:                                  # addi / ori
            a = (hi[ra] + (sx16(imm) if op == 14 else imm)) & 0xffffffff
            s = img.cstr(a)
            if s: strs.append(s)
            else: refs.append(a)
        elif op in (32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 48, 49, 50, 51, 52, 53, 54, 55) and ra in hi:
            refs.append((hi[ra] + sx16(imm)) & 0xffffffff)                 # load/store lo(rX)
        elif op == 18 and (w & 3) == 1:                                    # bl
            li = w & 0x03fffffc
            if li & 0x02000000: li -= 0x04000000
            calls.append((pc + li) & 0xffffffff)
    return strs, calls, refs

def scan_mips(img, start, size):
    hi = {}; strs = []; calls = []; refs = []
    code = img.read(start, size) or b''
    for k in range(0, len(code) - 3, 4):
        w, = struct.unpack_from('<I', code, k); op = w >> 26; pc = start + k
        rs, rt, imm = (w >> 21) & 31, (w >> 16) & 31, w & 0xffff
        if op == 0x0f: hi[rt] = imm << 16                                  # lui
        elif op in (0x09, 0x0d, 0x19) and rs in hi:                        # addiu / ori / daddiu
            a = (hi[rs] + (imm if op == 0x0d else sx16(imm))) & 0xffffffff
            s = img.cstr(a)
            if s: strs.append(s)
            else: refs.append(a)
        elif op in (0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2b, 0x31, 0x39, 0x37, 0x3f, 0x1e, 0x1f) and (rs in hi or (rs == 28 and img.gp)):
            base = img.gp if rs == 28 else hi[rs]
            refs.append((base + sx16(imm)) & 0xffffffff)                   # load/store lo(rX) or gp-relative
        elif op == 0x09 and rs == 28 and img.gp:
            a = (img.gp + sx16(imm)) & 0xffffffff
            s = img.cstr(a)
            if s: strs.append(s)
            else: refs.append(a)
        elif op == 0x03:                                                   # jal
            calls.append(((pc + 4) & 0xf0000000) | ((w & 0x03ffffff) << 2))
    return strs, calls, refs


# ---------------- fingerprints (processor-independent features) ----------------
PPC_W = {32: 'w', 33: 'w', 36: 'w', 37: 'w', 34: 'b', 35: 'b', 38: 'b', 39: 'b', 40: 'h', 41: 'h',
         42: 'h', 43: 'h', 44: 'h', 45: 'h', 48: 'f', 49: 'f', 52: 'f', 53: 'f', 50: 'd', 51: 'd', 54: 'd', 55: 'd'}
MIPS_W = {0x20: 'b', 0x24: 'b', 0x28: 'b', 0x21: 'h', 0x25: 'h', 0x29: 'h', 0x23: 'w', 0x2b: 'w',
          0x31: 'f', 0x39: 'f', 0x35: 'd', 0x3d: 'd'}

def fval(bits):
    v = struct.unpack('>f', struct.pack('>I', bits & 0xffffffff))[0]
    if v != v or abs(v) > 1e12: return None
    return 'F%.5g' % v

def feat_ppc(img, start, size):
    """Multiset of field accesses (width, offset), constants and float literals, plus counts."""
    items = collections.Counter(); hi = {}; br = back = ret = 0
    code = img.read(start, size) or b''
    for k in range(0, len(code) - 3, 4):
        w, = struct.unpack_from('>I', code, k); op = w >> 26
        rd, ra, imm = (w >> 21) & 31, (w >> 16) & 31, w & 0xffff
        if op == 15 and ra == 0: hi[rd] = imm << 16
        elif op in PPC_W:
            if ra in hi:
                if op in (48, 49):
                    b = img.read((hi[ra] + sx16(imm)) & 0xffffffff, 4)
                    if b and len(b) == 4:
                        f = fval(struct.unpack('>I', b)[0])
                        if f: items[f] += 1
                elif op in (50, 51):
                    b = img.read((hi[ra] + sx16(imm)) & 0xffffffff, 8)
                    if b and len(b) == 8:
                        f = fval(struct.unpack('>I', struct.pack('>f', struct.unpack('>d', b)[0]))[0]) if abs(struct.unpack('>d', b)[0]) < 1e30 else None
                        if f: items[f] += 1
            elif ra not in (0, 1, 2, 13):
                items['%s%d' % (PPC_W[op], sx16(imm))] += 1
        elif op == 14 and ra == 0 and sx16(imm) not in (-1, 0, 1): items['C%d' % sx16(imm)] += 1   # li
        elif op == 11 and sx16(imm) not in (0,): items['C%d' % sx16(imm)] += 1                     # cmpwi
        elif op == 10 and imm not in (0,): items['C%d' % imm] += 1                                  # cmplwi
        elif op == 16:
            br += 1
            if w & 0x8000: back += 1
        elif w == 0x4e800020: ret += 1
    return items, (len(code) // 4, br, back, ret)

def feat_mips(img, start, size):
    items = collections.Counter(); hi = {}; val = {}; br = back = ret = 0
    code = img.read(start, size) or b''
    for k in range(0, len(code) - 3, 4):
        w, = struct.unpack_from('<I', code, k); op = w >> 26
        rs, rt, imm = (w >> 21) & 31, (w >> 16) & 31, w & 0xffff
        if op == 0x0f: hi[rt] = imm << 16; val[rt] = imm << 16
        elif op == 0x0d and rs in val and rs == rt: val[rt] |= imm
        elif op == 0x11 and rs == 4:                                             # mtc1
            if rt == 0: items['F0'] += 1
            elif rt in val:
                f = fval(val[rt])
                if f: items[f] += 1
        elif op in MIPS_W:
            if rs in hi or (rs == 28 and img.gp):
                if op == 0x31:
                    b = img.read(((img.gp if rs == 28 else hi[rs]) + sx16(imm)) & 0xffffffff, 4)
                    if b and len(b) == 4:
                        f = fval(struct.unpack('<I', b)[0])
                        if f: items[f] += 1
            elif rs not in (0, 29):
                items['%s%d' % (MIPS_W[op], sx16(imm))] += 1
        elif op in (0x09, 0x0d) and rs == 0 and sx16(imm) not in (-1, 0, 1): items['C%d' % (sx16(imm) if op == 9 else imm)] += 1
        elif op in (0x0a, 0x0b) and imm != 0: items['C%d' % (sx16(imm) if op == 0x0a else imm)] += 1   # slti/sltiu
        elif op in (4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17, 1) or (op == 0x11 and rs == 8):
            if op == 4 and rs == 0 and rt == 0: pass                              # b (unconditional)
            else:
                br += 1
                if w & 0x8000: back += 1
        elif w == 0x03e00008: ret += 1
    return items, (len(code) // 4, br, back, ret)

# PS2-only code (Sony SDK, DMA/VU/GS hardware, PS2_* files) has no GameCube twin.
PS2_ONLY = re.compile(r'^_*sce|PS2|Ps2|DMA|Dma[A-Z]|_VU|VU_|Vu[A-Z]|[Vv]if[A-Z0-9_]|^_*Gs[A-Z]|GS_|IOP|Iop[A-Z]|^_*[Ss]if[A-Z]|^_*libsd|cdvd|Cdvd|^_*sd[A-Z]')

def fingerprint_pass(G, P, m, rm, add, min_score, margin):
    """Pair unmatched functions whose features (field offsets, constants, floats,
    already-matched callees) agree, using IDF-weighted cosine similarity."""
    import math
    ug = [g for g in range(len(G.f)) if g not in m]
    up = [p for p in range(len(P.f)) if p not in rm and not PS2_ONLY.search(P.f[p][2])]
    def items(side, i, mapped):
        it = collections.Counter(side.feat[i][0])
        for c in side.calls[i]:
            if mapped is None:
                if c in rm: it['K%d' % c] += 1
            elif c in m: it['K%d' % m[c][0]] += 1
        return it
    gi = {g: items(G, g, True) for g in ug}; pi = {p: items(P, p, None) for p in up}
    df = collections.Counter()
    for it in pi.values(): df.update(it.keys())
    N = len(pi) + 1
    idf = {k: math.log(N / v) for k, v in df.items()}
    index = collections.defaultdict(list)
    for p, it in pi.items():
        for k in it:
            if df[k] <= 40: index[k].append(p)
    def norm(it): return math.sqrt(sum((c * idf.get(k, 0)) ** 2 for k, c in it.items())) or 1
    pn = {p: norm(it) for p, it in pi.items()}
    def cos(a, b, nb):
        s = sum(min(c, b[k]) * idf.get(k, 0) ** 2 for k, c in a.items() if k in b)
        return s / (norm(a) * nb)
    best_g = {}
    for g, it in gi.items():
        if not it: continue
        cand = collections.Counter()
        for k in it:
            if k in idf and df[k] <= 40:
                for p in index[k]: cand[p] += idf[k]
        scored = sorted(((cos(it, pi[p], pn[p]), p) for p, _ in cand.most_common(8) if size_ok(g, p, G, P, 0.6, 1.6)), reverse=True)
        if scored and scored[0][0] >= min_score and (len(scored) == 1 or scored[1][0] < margin * scored[0][0]):
            best_g[g] = scored[0]
    best_p = {}
    for g, (s, p) in best_g.items():
        if p not in best_p or s > best_p[p][0]: best_p[p] = (s, g)
    n = 0
    for g, (s, p) in best_g.items():
        if best_p[p][1] == g and sum(1 for x in best_g.values() if x[1] == p) == 1:
            n += add(g, p, 'fingerprint')
    return n

# ---------------- function tables ----------------
def read_gc_syms(path):
    pat = re.compile(r"^(\S+)\s*=\s*\.text:(0x[0-9a-fA-F]+);.*\btype:function\b.*\bsize:(0x[0-9a-fA-F]+)")
    return sorted((int(m[2], 16), int(m[3], 16), m[1]) for m in map(pat.search, open(path)) if m)

def read_ps2(path):
    out = []
    for r in csv.DictReader(open(path), delimiter='\t'):
        if r['bind'] in ('GLOBAL', 'LOCAL', 'WEAK') and r['name'] not in ('', 'DEFAULT'):
            try: out.append((int(r['ps2_addr'], 16), int(r['size']), r['name']))
            except ValueError: pass
    return sorted(set(out))

def known_names(G, P):
    """Map GC function -> PS2 function for every name in symbols.txt that means exactly one PS2 function."""
    pcount = collections.Counter(n for *_, n in P.f); gcount = collections.Counter(n for *_, n in G.f)
    pidx = {n: i for i, (_, _, n) in enumerate(P.f) if pcount[n] == 1}
    plain = collections.defaultdict(list)
    for i, (_, _, n) in enumerate(P.f):
        klass, method = mangle.split(n)
        if klass: plain[mangle.readable(klass) + '::' + method].append(i)
    found = {}; other = {}
    for g, (_, _, n) in enumerate(G.f):
        if gcount[n] > 1 or UNK.match(n): continue
        if n in pidx: found[g] = pidx[n]
        elif '::' in n:
            if len(plain[n]) == 1: other[g] = plain[n][0]
        else:
            try: n = mangle.convert(n)
            except mangle.Unsupported: continue
            if n in pidx: other[g] = pidx[n]
    used = collections.Counter([*found.values(), *other.values()])
    found.update({g: p for g, p in other.items() if used[p] == 1})
    return found

def gc_method_tables(path, img, side):
    """Tables of the GC data sections: pairs of (this offset, function). Return lists of function indexes."""
    out = []
    for m in re.finditer(r'^\S+ = \.(?:data|rodata):0x([0-9A-Fa-f]{8});.*size:0x([0-9A-Fa-f]+)', open(path).read(), re.M):
        size = int(m[2], 16)
        b = img.read(int(m[1], 16), size) if size >= 16 and size % 8 == 0 else None
        if not b or len(b) < size: continue
        w = struct.unpack('>%dI' % (size // 4), b); f = [side.addr.get(x) for x in w[1::2]]
        if sum(x is not None for x in f) >= 2 and not any(x in side.addr for x in w[0::2]): out.append(f[1:])
    return out

def ps2_method_tables(path, img, side):
    """The __vt__ objects of the PS2 build, in the same form."""
    d = Path(path).read_bytes(); out = []
    shoff, = struct.unpack_from('<I', d, 0x20); es, n, _ = struct.unpack_from('<HHH', d, 0x2e)
    sh = [struct.unpack_from('<IIIIIIIIII', d, shoff + i * es) for i in range(n)]
    for s in sh:
        if s[1] != 2: continue
        names = sh[s[6]][4]
        for k in range(s[5] // 16):
            o, addr, size = struct.unpack_from('<III', d, s[4] + k * 16)
            if d[names + o:names + o + 6] == b'__vt__':
                b = img.read(addr, size) or b''
                out.append([side.addr.get(x) for x in struct.unpack('<%dI' % (len(b) // 4), b[:len(b) // 4 * 4])][2:])
    return out

def common_slots(a, b, known):
    """Longest chain of slots (i, j), rising on both sides, whose functions are a known pair."""
    where = collections.defaultdict(list)
    for j, x in enumerate(b):
        if x is not None: where[x].append(j)
    points = sorted(((i, j) for i, x in enumerate(a) if x in known for j in where.get(known[x], ())), key=lambda t: (t[0], -t[1]))
    tails = []; index = []; back = {}
    for k, (_, j) in enumerate(points):
        q = bisect.bisect_left(tails, j)
        if q == len(tails): tails.append(j); index.append(k)
        else: tails[q] = j; index[q] = k
        back[k] = index[q - 1] if q else None
    chain = []; k = index[-1] if index else None
    while k is not None: chain.append(points[k]); k = back[k]
    return chain[::-1]

def inherited_differently(g, p, gc_tables, ps2_tables):
    """True when one side has the function in a single class and the other in three or more. A subclass of one
    build can override a method that the other only inherits; its slot then shows the name of the base class."""
    a, b = gc_tables.get(g, 0), ps2_tables.get(p, 0)
    return min(a, b) == 1 and max(a, b) >= 3

def in_tables(side):
    """Map function -> number of method tables that contain it."""
    return collections.Counter(x for t in side.methods for x in set(t) if x is not None)

def table_pass(G, P, known):
    """Pair method tables that share two or more known methods without a contradiction, and read
    the unknown slots between known ones when both sides have equally many. Return {g: p}."""
    owners = collections.defaultdict(set)
    for i, t in enumerate(P.methods):
        for x in t: owners[x].add(i)
    votes = collections.defaultdict(collections.Counter)
    for f in G.methods:
        kn = {x for x in f if x in known}
        scored = []
        shared = collections.Counter(i for x in kn for i in owners.get(known[x], ()))
        for i, most in shared.items():
            if most < 2 or len(kn) - most > most // 10: continue      # the chain can only be shorter
            chain = common_slots(f, P.methods[i], known); same = len({f[a] for a, _ in chain}); miss = len(kn) - same
            if same >= 2 and miss <= same // 10:
                scored.append(((same - 2 * miss, -abs(len(P.methods[i]) - len(f))), i, chain))
        if not scored: continue
        best = max(s[0] for s in scored); per = []
        for score, i, chain in scored:
            if score != best: continue
            t = P.methods[i]; got = {}; points = [(-1, -1)] + chain + [(len(f), len(t))]
            for (i0, j0), (i1, j1) in zip(points, points[1:]):
                if i1 - i0 == j1 - j0:
                    for q in range(1, i1 - i0):
                        if f[i0 + q] is not None and t[j0 + q] is not None: got[f[i0 + q]] = t[j0 + q]
            per.append(got)
        for g in set.intersection(*map(set, per)):      # tables that fit equally well must agree
            if len({got[g] for got in per}) == 1: votes[g][per[0][g]] += 1
    out = {}; used = set(known.values()); gc_tables, ps2_tables = in_tables(G), in_tables(P)
    for g, c in votes.items():
        (p, n), *rest = c.most_common()
        if inherited_differently(g, p, gc_tables, ps2_tables): continue
        if g not in known and p not in used and not (rest and rest[0][1] * 4 > n) and size_ok(g, p, G, P, 0.25, 4.0): out[g] = p
    twice = collections.Counter(out.values())
    return {g: p for g, p in out.items() if twice[p] == 1}

class Side:
    methods = ()

    def table(self, img, addr, big):
        """Function pointers in a data table (vtable), in order; tolerates a short header."""
        out = []; miss = 0
        for k in range(0, 4 * 160, 4):
            b = img.read(addr + k, 4)
            if not b or len(b) < 4: break
            v, = struct.unpack('>I' if big else '<I', b)
            j = self.addr.get(v)
            if j is not None: out.append(j); miss = 0
            else:
                miss += 1
                if miss > (3 if not out else 2): break
        return out

    def __init__(self, funcs, img, scan):
        self.f = funcs; self.addr = {a: i for i, (a, s, n) in enumerate(funcs)}
        self.strs = []; self.calls = []; self.tables = []; self.callers = collections.defaultdict(list)
        self.refs = []; self.users = collections.defaultdict(set); self.feat = []
        big = scan is scan_ppc
        for i, (a, s, n) in enumerate(funcs):
            self.feat.append((feat_ppc if big else feat_mips)(img, a, s))
            st, cl, rf = scan(img, a, s)
            self.strs.append(st)
            tables = []
            for r in rf:
                tb = self.table(img, r, big)
                if len(tb) >= 2 and tb not in tables: tables.append(tb)
            self.tables.append(tables)
            seen = []
            for r in rf:
                if r not in seen: seen.append(r)
            self.refs.append(seen)
            for r in seen: self.users[r].add(i)
            seq = []
            for t in cl:
                j = self.addr.get(t)
                if j is not None and j not in seq: seq.append(j)
            self.calls.append(seq)
            for j in seq: self.callers[j].append(i)
        self.owners = collections.defaultdict(set)
        for i, st in enumerate(self.strs):
            for s in st: self.owners[s].add(i)

def size_ok(g, p, G, P, lo=0.5, hi=2.0):
    a, b = G.f[g][1], P.f[p][1]
    return b > 0 and lo <= a / b <= hi

def match(G, P, seeds=(), fp_score=0.5, fp_margin=0.8):
    """Return dict g -> (p, method)."""
    m = {}; rm = {}
    def add(g, p, how):
        if g in m or p in rm: return False
        m[g] = (p, how); rm[p] = g; return True
    for g, p in seeds: add(g, p, 'name')
    # 1. unique-string votes, mutual best
    votes = collections.defaultdict(collections.Counter)
    for s, og in G.owners.items():
        op = P.owners.get(s)
        if op and len(og) == 1 and len(op) == 1:
            votes[next(iter(og))][next(iter(op))] += 1
    best_p = {}
    for g, c in votes.items():
        (p, n), *rest = c.most_common()
        if not rest or rest[0][1] < n: best_p[g] = p
    back = collections.defaultdict(list)
    for g, p in best_p.items(): back[p].append(g)
    for g, p in best_p.items():
        if len(back[p]) == 1 and size_ok(g, p, G, P, 0.33, 3.0): add(g, p, 'string')
    # 1b. identical full string list (non-unique strings) with a unique signature
    sig_g = collections.defaultdict(list); sig_p = collections.defaultdict(list)
    for i, st in enumerate(G.strs):
        if len(st) >= 2: sig_g[tuple(st)].append(i)
    for i, st in enumerate(P.strs):
        if len(st) >= 2: sig_p[tuple(st)].append(i)
    for k, gs in sig_g.items():
        ps = sig_p.get(k)
        if ps and len(gs) == 1 and len(ps) == 1 and size_ok(gs[0], ps[0], G, P, 0.33, 3.0):
            add(gs[0], ps[0], 'string-list')
    # 2. call graph and link-order propagation to a fixed point
    def segments(cg, cp):
        """Split callee lists at already-matched pairs; yield equal-length gaps."""
        pos = [(i, cp.index(m[a][0])) for i, a in enumerate(cg) if a in m and m[a][0] in cp]
        last_i = last_j = -1
        for i, j in pos + [(len(cg), len(cp))]:
            if j <= last_j: continue
            yield cg[last_i + 1:i], cp[last_j + 1:j]
            last_i, last_j = i, j
    dmap = {}
    changed = True
    def read_tables():
        found = False
        while True:
            new = [add(g, p, 'table') for g, p in table_pass(G, P, {g: p for g, (p, _) in m.items()}).items()]
            if not any(new): return found
            found = True
    read_tables()
    while changed:
        changed = read_tables()
        for g, (p, _) in list(m.items()):
            for sg, sp in segments(G.calls[g], P.calls[p]):
                sg = [x for x in sg if x not in m]; sp = [x for x in sp if x not in rm]
                if sg and len(sg) == len(sp):
                    for a, b in zip(sg, sp):
                        if size_ok(a, b, G, P): changed |= add(a, b, 'callee')
            tg, tp = G.tables[g], P.tables[p]
            if tg and len(tg) == len(tp):
                for a_t, b_t in zip(tg, tp):
                    if len(a_t) == len(b_t):
                        for a, b in zip(a_t, b_t):
                            if a not in m and b not in rm and size_ok(a, b, G, P, 0.33, 3.0): changed |= add(a, b, 'vtable')
            rg, rp = G.refs[g], P.refs[p]
            if rg and len(rg) == len(rp):
                for a_d, b_d in zip(rg, rp):
                    dmap.setdefault(a_d, b_d)
                    if dmap[a_d] != b_d: continue
                    ug_ = [x for x in G.users[a_d] if x not in m]; up_ = [x for x in P.users[b_d] if x not in rm]
                    if len(ug_) == 1 and len(up_) == 1 and size_ok(ug_[0], up_[0], G, P):
                        changed |= add(ug_[0], up_[0], 'global')
            ug = sorted(x for x in G.callers[g] if x not in m); up = sorted(x for x in P.callers[p] if x not in rm)
            if len(ug) == 1 and len(up) == 1 and size_ok(ug[0], up[0], G, P):
                changed |= add(ug[0], up[0], 'caller')
            elif 1 < len(ug) == len(up) <= 6 and all(size_ok(a, b, G, P) for a, b in zip(ug, up)):
                for a, b in zip(ug, up): changed |= add(a, b, 'caller-order')
        for a, (b, how) in order_fill(G, P, m, align=False).items():
            changed |= add(a, b, how)
        if not changed and fp_score is not None:
            changed = fingerprint_pass(G, P, m, rm, add, fp_score, fp_margin) > 0
    # Size-aligned link order is the weakest pass (about 2 in 3 correct on held-out
    # names), so it runs once at the end and never seeds other passes.
    for a, (b, how) in order_fill(G, P, m, align=True).items():
        add(a, b, how)
    return m

ALIGN_EXTRA, ALIGN_MAX, ALIGN_TOL = 15, 80, 1.5

# Confidence per method, from held-out tests (30% of the independent names hidden, 6 runs,
# 2026-12-25): string/global/vtable/table 98-100%, caller 96%, callee 95%, order 92%,
# caller-order 80%, order-aligned 40%, fingerprint 38% (13 cases only).
CONFIDENCE = {'table': 'high', 'string': 'high', 'string-list': 'high', 'caller': 'high', 'vtable': 'high',
              'order': 'high', 'global': 'high', 'callee': 'high',
              'caller-order': 'medium', 'fingerprint': 'low', 'order-aligned': 'low'}

def order_fill(G, P, m, align=True):
    """Pair unmatched GC functions between two matched neighbours by link order.
    Equal-size gaps pair 1:1 ('order'); when PS2 has a few extra functions
    (inlined or dropped on GC) a size-cost alignment is used ('order-aligned')."""
    import math
    out = {}
    anchors = sorted((g, p) for g, (p, _) in m.items())
    taken = set(p for p, _ in m.values())
    for (g0, p0), (g1, p1) in zip(anchors, anchors[1:]):
        if not (p0 < p1 <= p0 + 200): continue
        Gs = [g for g in range(g0 + 1, g1)]; Ps = [p for p in range(p0 + 1, p1) if p not in taken]
        if not Gs or not Ps: continue
        if len(Gs) == len(Ps):
            if all(size_ok(a, b, G, P) for a, b in zip(Gs, Ps)):
                for a, b in zip(Gs, Ps): out[a] = (b, 'order')
        elif align and len(Gs) < len(Ps) <= len(Gs) + ALIGN_EXTRA and len(Ps) <= ALIGN_MAX:
            n, k = len(Gs), len(Ps); INF = float('inf')
            D = [[INF] * (k + 1) for _ in range(n + 1)]
            for j in range(k + 1): D[0][j] = 0
            for i in range(1, n + 1):
                for j in range(i, k + 1):
                    c = abs(math.log(max(G.f[Gs[i-1]][1], 4) / max(P.f[Ps[j-1]][1], 4)))
                    D[i][j] = min(D[i][j-1], D[i-1][j-1] + c)
            i, j, pairs = n, k, []
            while i > 0:
                if j > i and D[i][j] == D[i][j-1]: j -= 1
                else: pairs.append((Gs[i-1], Ps[j-1])); i -= 1; j -= 1
            if all(abs(math.log(max(G.f[a][1], 4) / max(P.f[b][1], 4))) < math.log(ALIGN_TOL) for a, b in pairs):
                for a, b in pairs: out[a] = (b, 'order-aligned')
    return out

HOLDOUT = {}  # what the validation processes share

def holdout(seed):
    """Hide 30% of the fair names; return how many, and (method, right) for those found again."""
    import random
    known, fair = HOLDOUT['known'], HOLDOUT['fair']
    hid = set(random.Random(seed).sample(fair, len(fair) * 3 // 10))
    m = match(HOLDOUT['G'], HOLDOUT['P'], seeds=[(g, p) for g, p in known.items() if g not in hid])
    return len(hid), [(m[g][1], m[g][0] == known[g]) for g in sorted(hid) if g in m]

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--dol', default=ROOT / 'orig/GJXP51/sys/main.dol')
    ap.add_argument('--gc', default=ROOT / 'config/GJXP51/symbols.txt')
    ap.add_argument('--elf', default=ROOT / 'tools/ref/vexx_ps2/XXXX_123.45_PS2')
    ap.add_argument('--ps2', default=ROOT / 'analysis-notes/runs/root-data/vexx_ps2_funcs.tsv')
    ap.add_argument('--names', default=ROOT / 'tools/names/names.tsv', help='names that are not scored')
    ap.add_argument('--runs', type=int, default=3, help='validation runs, side by side')
    ap.add_argument('--output')
    a = ap.parse_args()
    gimg, _ = load_dol(a.dol); gimg.gp = None
    G = Side(read_gc_syms(a.gc), gimg, scan_ppc); pimg = load_elf(a.elf)
    P = Side(read_ps2(a.ps2), pimg, scan_mips)
    G.methods = gc_method_tables(a.gc, gimg, G); P.methods = ps2_method_tables(a.elf, pimg, P)
    known = known_names(G, P)
    unk = [g for g, (_, _, n) in enumerate(G.f) if UNK.match(n)]
    print(f'GC functions {len(G.f)}, unnamed {len(unk)}, PS2 functions {len(P.f)}, known pairs {len(known)}')
    print(f'method tables: GC {len(G.methods)}, PS2 {len(P.methods)}')
    print(f'GC functions with strings {sum(1 for s in G.strs if s)}, PS2 {sum(1 for s in P.strs if s)}')
    # validation: hide 30% of the names that do not come from this matcher, three times
    ours = set()
    if Path(a.names).exists():
        with open(a.names, newline='') as f: ours = {int(r['address'], 16) for r in csv.DictReader(f, delimiter='\t')}
    fair = sorted(g for g in known if G.f[g][0] not in ours)
    acc = collections.Counter(); tot = collections.Counter(); hidden = 0
    HOLDOUT.update(G=G, P=P, known=known, fair=fair)
    with multiprocessing.get_context('fork').Pool(min(a.runs, 6) or 1) as pool:
        for count, results in pool.map(holdout, range(a.runs)):
            hidden += count
            for how, right in results: tot[how] += 1; acc[how] += right
    if hidden:
        print(f'validation ({a.runs} runs, {hidden} hidden names, found {100*sum(tot.values())/hidden:.1f}%, right {100*sum(acc.values())/max(1, sum(tot.values())):.1f}%):')
        for k in sorted(tot, key=lambda k: -tot[k]): print(f'  {k:13s} {acc[k]}/{tot[k]} = {100*acc[k]/tot[k]:.1f}%')
    m = match(G, P, seeds=known.items())
    c = collections.Counter(m[g][1] for g in unk if g in m)
    print(f'unnamed GC functions given a PS2 name: {sum(c.values())}/{len(unk)}', dict(c.most_common()))
    cc = collections.Counter(CONFIDENCE.get(m[g][1], 'untested') for g in unk if g in m)
    print('by confidence:', dict(cc.most_common()))
    if a.output:
        with open(a.output, 'w', newline='') as f:
            w = csv.writer(f, delimiter='\t', lineterminator='\n')
            w.writerow(['gc_address', 'gc_size', 'gc_name', 'method', 'confidence', 'ps2_address', 'ps2_size', 'ps2_name'])
            for g in unk:
                if g in m:
                    p, how = m[g]
                    w.writerow(['0x%08X' % G.f[g][0], G.f[g][1], G.f[g][2], how, CONFIDENCE.get(how, 'untested'), '0x%08X' % P.f[p][0], P.f[p][1], P.f[p][2]])
if __name__ == '__main__':
    main()
