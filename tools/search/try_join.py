#!/usr/bin/env python3
"""Measure how many units of one original source file already compile together as one file.

usage: [VERBOSE=1] python3 tools/search/try_join.py NAME.cpp [flag...]     NAME.cpp is a row of tools/names/source_files.tsv; default flag: -mps-float

Nothing in the repository changes; copies and objects go to build/tmp/try_join/. The units are glued in segments, each piece is accepted only when all still
compile, and then the segments are merged. Every function is compared with the retail object (relocated fields are masked, so constants are NOT compared).
"left out" lists the first message for each unit that clashes: a type, helper or declaration of its own. Needs a complete build (the retail objects).
The compiler can stop without a message and write no functions; that counts as a clash ("silent stop")."""
import collections, json, os, re, struct, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = 'build/tmp/try_join/' + ''.join(c for c in sys.argv[1] if c.isalnum()) if len(sys.argv) > 1 else ''
CC = 'build/compilers/ProDG/3.9.3/ngccc.exe'
WORKERS = 3


def functions(path):
    """name -> code of each function, with the relocated fields and the branches that leave the function set to 0"""
    b = open(path, 'rb').read()
    sh, = struct.unpack('>I', b[32:36]); n, = struct.unpack('>H', b[48:50])
    S = [struct.unpack('>10I', b[sh + 40 * i:sh + 40 * i + 40]) for i in range(n)]
    tab = next((s for s in S if s[1] == 2), None)
    if not tab: return {}
    base = S[tab[6]][4]
    name = lambda o: b[base + o:b.index(b'\0', base + o)].decode('latin1')
    sym = [struct.unpack('>IIIBBH', b[tab[4] + 16 * i:tab[4] + 16 * i + 16]) for i in range(tab[5] // 16)]
    code = {i: bytearray(b[s[4]:s[4] + s[5]]) for i, s in enumerate(S) if s[1] == 1 and s[2] & 4}
    for s in S:
        if s[1] != 4 or s[7] not in code: continue
        for k in range(s[5] // 12):
            o, info, add = struct.unpack('>IIi', b[s[4] + 12 * k:s[4] + 12 * k + 12]); t = info & 255; o &= ~3
            w, = struct.unpack('>I', code[s[7]][o:o + 4]); y = sym[info >> 8]
            if t in (10, 11):
                mask = 0x3FFFFFC if t == 10 else 0xFFFC
                w = w & ~mask | ((y[1] + add - o) & mask if y[5] == s[7] else 0)
            else: w &= {109: 0xFFE00000, 1: 0, 26: 0}.get(t, 0xFFFF0000)
            code[s[7]][o:o + 4] = struct.pack('>I', w)
    out = {}
    F = [(name(y[0]), y[5], y[1], y[2]) for y in sym if y[3] & 15 == 2 and y[5] in code]
    for f, sec, v, size in F:
        size = size or min([x[2] for x in F if x[1] == sec and x[2] > v] + [len(code[sec])]) - v
        q = code[sec][v:v + size]
        for o in range(0, size - 3, 4):
            w, = struct.unpack('>I', q[o:o + 4])
            if w >> 26 in (16, 18):
                mask = 0x3FFFFFC if w >> 26 == 18 else 0xFFFC; d = w & mask; d -= mask + 4 if d > mask // 2 else 0
                if d == 0 or not 0 <= o + d < size: q[o:o + 4] = struct.pack('>I', w & ~mask)
        out[f] = bytes(q)
    return out


def main():
    if len(sys.argv) < 2: sys.exit(__doc__)
    os.chdir(ROOT); start = time.time(); os.makedirs(OUT, exist_ok=True)
    row = next(l.split('\t') for l in open('tools/names/source_files.tsv') if l.startswith(sys.argv[1] + '\t'))
    lo, hi = int(row[3], 16), int(row[4], 16); flags = sys.argv[2:] or ['-mps-float']
    units, cur = [], ''
    for l in open('config/GJXP51/splits.txt'):
        if l[:1] not in '\t \n': cur = l.strip().rstrip(':')
        m = re.match(r'\s+\.text\s+start:0x(\w+) end:0x(\w+)', l)
        if m and cur.startswith('game/') and lo <= int(m[1], 16) < hi: units.append((int(m[1], 16), cur))
    units = [u for _, u in sorted(units)]
    fix = json.load(open('tools/sym_fixups.json')); obj = lambda u: os.path.basename(u)[:-4] + '.o'
    retail = {u: functions('build/GJXP51/obj/game/' + obj(u)) for u in units}
    text = {u: open('src/' + u).read() for u in units}
    env = dict(os.environ, SN_NGC_PATH=ROOT + '/build/compilers/ProDG/3.9.3')
    args = [CC] + '-O2 -I include -I src -I src/game -I src/Speed/GameCube/bWare/GameCube/dolphinsdk/include -I include/libc -DTARGET_GC -I build/GJXP51/include ' \
        '-DBUILD_VERSION=0 -DVERSION_GJXP51 -DNDEBUG=1 -DMATCHING_BUILD -O2 -G0 -x c++'.split() + flags + ['-c', '-o']

    def test(tag, L):
        c, o = f'{OUT}/{tag}.cpp', f'{OUT}/{tag}.o'
        open(c, 'w').write(''.join(f'#line 1 "{u}"\n{text[u]}\n' for u in L))
        if os.path.exists(o): os.remove(o)
        r = subprocess.run([sys.executable, 'tools/run_compiler.py', 'build/tools/wibo'] + args + [o, c], env=env, capture_output=True, text=True)
        if not os.path.exists(o):
            e = [l for l in (r.stdout + r.stderr).splitlines() if re.search(r':\d+: ', l) and not re.search('warning|previous|candidates', l)]
            return e or ['no object: ' + (r.stdout + r.stderr)[-200:]], {}
        g = functions(o); res = {}
        for u in L:
            safe = {b: a for a, b, *_ in fix.get(obj(u), [])}
            for f, x in retail[u].items():
                m = g.get(safe.get(f, f)); res[u, f] = 'missing' if m is None else 'same' if m == x else 'differs'
        return None if 'missing' not in res.values() else ['silent stop'], res

    def grow(tag, L, cand, step):
        L, why = list(L), {}
        def add(b):
            nonlocal L
            e, _ = test(tag, L + b)
            if e is None: L = L + b
            elif len(b) == 1: why[b[0]] = e[0]
            else: add(b[:len(b) // 2]); add(b[len(b) // 2:])
        for i in range(0, len(cand), step): add(cand[i:i + step])
        return L, why

    with ThreadPoolExecutor(WORKERS) as ex:
        alone = [x for r in ex.map(lambda q: test(f'one{q[0]}', [q[1]]), enumerate(units)) for x in (r[1] or {'?': 'no compile'}).items()]
        print(f'{sys.argv[1]}: {len(units)} units; alone with {" ".join(flags)}:', dict(collections.Counter(v for _, v in alone)), f'{time.time() - start:.0f} s', flush=True)
        S = [r for r in ex.map(lambda i: grow(f's{i}', [], units[i:i + 50], 8), range(0, len(units), 50))]; why = {u: x for _, w in S for u, x in w.items()}
        S = [L for L, _ in S]
        while len(S) > 1:
            J = [sorted(S[i:i + 2], key=len, reverse=True) + [[]] for i in range(0, len(S), 2)]
            R = list(ex.map(lambda q: grow(f'm{len(S)}_{q[0]}', q[1][0], q[1][1], 16), enumerate(J)))
            for _, w in R: why.update(w)
            S = [L for L, _ in R]
    e, res = test('joined', S[0])
    print(f'  together without a change: {len(S[0])} of {len(units)} units, functions:', dict(collections.Counter(res.values())), e or '', f'{time.time() - start:.0f} s')
    for (u, f), v in res.items():
        if v != 'same': print('   ', v, u, f)
    kinds = collections.Counter(re.sub(r"`[^']*'", 'X', re.sub(r'^\S+:\d+: ', '', x)) for x in why.values())
    print('  left out:', ', '.join(f'{n}x {k}' for k, n in kinds.most_common(6)))
    if os.environ.get('VERBOSE'):
        for u, x in why.items(): print('   ', u, '|', x[:150])


if __name__ == '__main__': main()
