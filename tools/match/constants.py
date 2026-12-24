#!/usr/bin/env python3
"""Compare the values of the constants that a unit loads with retail (check.py compares only the instructions).

usage: python3 tools/match/constants.py UNIT...
For each function with the same number of instructions, each pair of relocations at the same place must name the same symbol, or
read-only data with the same bytes (4 for lfs, 8 for lfd, the text for a string). Prints the pairs that differ in value."""
import re, struct, subprocess, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
OD = str(ROOT / 'build/binutils/powerpc-eabi-objdump')
dol = (ROOT / 'build/GJXP51/main.dol').read_bytes()  # byte-identical to retail (build.sha1)
off = struct.unpack('>18I', dol[0:72]); adr = struct.unpack('>18I', dol[72:144]); siz = struct.unpack('>18I', dol[144:216])
def image(a, n):
    for o, b, s in zip(off, adr, siz):
        if s and b <= a < b + s: return dol[o + a - b:o + a - b + n]
addresses = {}
for l in open(ROOT / 'config/GJXP51/symbols.txt'):
    m = re.match(r'(\S+) = \.\w+:0x([0-9A-Fa-f]+);', l)
    if m: addresses[m[1]] = int(m[2], 16)
def functions(p):
    t = subprocess.run([OD, '-dr', '-M', 'broadway', p], capture_output=True, text=True).stdout
    out = {}; f = None
    for l in t.split('\n'):
        m = re.match(r'[0-9a-f]+ <(.*)>:', l)
        if m: f = m[1]; out[f] = []; continue
        m = re.match(r'\s*[0-9a-f]+:\t(?:[0-9a-f]{2} ){4}\t(\S+)', l)
        if m: out[f].append([m[1].rstrip('+-'), None]); continue
        m = re.search(r'R_PPC_ADDR16_LO\s+(\S+)', l)
        if m and f and out[f]: out[f][-1][1] = m[1]
    return out
def sections(p):
    t = subprocess.run([OD, '-s', p], capture_output=True, text=True).stdout; out = {}; s = None
    for l in t.split('\n'):
        m = re.match(r'Contents of section (\S+):', l)
        if m: s = m[1]; out[s] = b''; continue
        m = re.match(r' [0-9a-f]+ ((?:[0-9a-f]+ ){1,4})', l)
        if m and s: out[s] += bytes.fromhex(m[1].replace(' ', ''))
    return out
def symbols(p):
    out = {}
    for l in subprocess.run([OD, '-t', p], capture_output=True, text=True).stdout.split('\n'):
        m = re.match(r'([0-9a-f]{8}) .{7} (\S+)\t[0-9a-f]+ (?:\.hidden )?(\S+)$', l)
        if m: out[m[3]] = (m[2], int(m[1], 16))
    return out
def value(name, op, ours, table):
    m = re.match(r'(.*?)([+-]0x[0-9a-f]+)?$', name); base = m[1]; add = int(m[2] or '0', 16)
    size = {'lfs': 4, 'lfd': 8, 'lwz': 4, 'lbz': 1, 'lhz': 2}.get(op, 0)
    data = None
    if ours is not None:
        s, o = table.get(base, (base, 0))
        if s in ours and s.startswith('.'): data = ours[s][o + add:o + add + (size or 64)]
    if data is None:
        a = addresses.get(base)
        if a is None:
            m = re.match(r'lbl_([0-9A-Fa-f]{8})$', base); a = int(m[1], 16) if m else None
        if a is None: return base
        data = image(a + add, size or 64)
        if data is None: return base
    return data if size else data.split(b'\0')[0]
for u in sys.argv[1:]:
    u = u.split('/')[-1]; r = f'{ROOT}/build/GJXP51/obj/game/{u}.o'; o = f'{ROOT}/build/GJXP51/src/game/{u}.o'
    R, B, S, T = functions(r), functions(o), sections(o), symbols(o); bad = 0
    RS, RT = sections(r), symbols(r); compared = 0
    for f, a in R.items():
        b = B.get(f)
        if not b or len(a) != len(b) or [x[0] for x in a] != [x[0] for x in b]: continue
        for i, (x, y) in enumerate(zip(a, b)):
            if not x[1] or not y[1] or x[1] == y[1]: continue
            v, w = value(x[1], x[0], None if x[1][:4] == 'lbl_' else RS, RT), value(y[1], y[0], S, T)
            compared += 1
            if v != w:
                bad += 1
                if bad <= 12: print(f'  {u} {f} instruction {i} {x[0]}: retail {x[1]} {v!r:.40}, ours {y[1]} {w!r:.40}')
    print(f'{u}: {bad} of {compared} constants differ')
