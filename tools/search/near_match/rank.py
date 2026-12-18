"""usage: rank.py [--build] [--max-delta N] [--top K] [unit ...]

Ranks open (NonMatching) game units by how close they are to retail.
With no units given, takes every Object(NonMatching, "game/*.cpp") from configure.py and skips
src/game files with uncommitted edits. --build first runs ninja on their objects.
For each unit it aligns retail vs local disassembly with difflib (registers and branch targets
normalised) and prints `unit ours/retail shapeops=K :: <diff ops>`; sorted by shape ops.
Units with a tiny local object are stubs — the --max-delta size filter drops them."""
import os, re, sys, subprocess, difflib, argparse
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
OD = ROOT + '/build/binutils/powerpc-eabi-objdump'

def dis(o):
    out = subprocess.run([OD, '-dr', o], capture_output=True, text=True).stdout
    ins = []
    for l in out.split('\n'):
        m = re.match(r'\s+[0-9a-f]+:\t(?:[0-9a-f]{2} ){4}\t(.*)', l)
        if m: ins.append(re.sub(r'\s+', ' ', m.group(1).split('<')[0]).strip())
    return ins

def norm(x): return re.sub(r'\b[rf]\d+\b', 'R', re.sub(r'^(b\S*) .*', r'\1', x))

def open_units():
    cfg = open(ROOT + '/configure.py').read()
    us = re.findall(r'Object\(NonMatching, "game/([^"]+)\.cpp"', cfg)
    dirty = set(os.path.basename(l.split()[-1])[:-4] for l in subprocess.run(
        ['git', 'status', '--short', 'src/game'], cwd=ROOT, capture_output=True, text=True).stdout.splitlines())
    return [u for u in us if u not in dirty]

ap = argparse.ArgumentParser(); ap.add_argument('units', nargs='*')
ap.add_argument('--build', action='store_true'); ap.add_argument('--max-delta', type=int, default=6)
ap.add_argument('--top', type=int, default=40); ap.add_argument('--width', type=int, default=600)
a = ap.parse_args()
us = a.units or open_units()
if a.build:
    subprocess.run(['ninja'] + [f'build/GJXP51/src/game/{u}.o' for u in us], cwd=ROOT, capture_output=True)
rows = []
for u in us:
    ro, lo = f'{ROOT}/build/GJXP51/obj/game/{u}.o', f'{ROOT}/build/GJXP51/src/game/{u}.o'
    if not (os.path.exists(ro) and os.path.exists(lo)): continue
    A, B = dis(ro), dis(lo)
    if not A or abs(len(A) - len(B)) > a.max_delta: continue
    sm = difflib.SequenceMatcher(None, [norm(x) for x in A], [norm(x) for x in B], autojunk=False)
    ops = [o for o in sm.get_opcodes() if o[0] != 'equal']
    desc = ' ;; '.join(f"{t}:{'|'.join(A[i1:i2])[:90]}=>{'|'.join(B[j1:j2])[:90]}" for t, i1, i2, j1, j2 in ops)
    rows.append((len(ops), abs(len(A) - len(B)), u, f'{u} {len(B)}/{len(A)} shapeops={len(ops)} :: {desc}'))
rows.sort()
for r in rows[:a.top]: print(r[3][:a.width])
