"""usage: hill.py <unit> <template.cpp> <list1.txt> [<list2.txt>] [--seed S] [--iters N] [--out DIR]

Random-swap / move hill-climb over statement order, scored against retail.
- The template contains @@S1@@ (and @@S2@@ for a second list). Each list file holds one
  statement per line, or blocks separated by a line `%%` for multi-line statements.
- One list: store-order search (fn_801aed2c, player_attack_recovery, fn_8019cdcc ...).
- Two lists: decouple load order from store order — list 1 = per-constant local declarations,
  list 2 = the stores (text_iterator_advance). Each step mutates one list.
Score = instruction-sequence similarity (difflib ratio, size-penalised), so it also works when
the size is still wrong; a candidate that verifies OK N/N is written to DIR/match_<seed>.cpp,
improvements to DIR/best_<seed>.cpp. Run several seeds in parallel (probe.py is pid-safe)."""
import os, re, sys, random, difflib, argparse, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import probe

def dis(o):
    out = subprocess.run([probe.OD, '-d', o], capture_output=True, text=True).stdout
    return [re.sub(r'\s+', ' ', l.split('\t', 2)[-1].strip()) for l in out.splitlines() if re.match(r'\s+[0-9a-f]+:\t', l)]

def load(p):
    t = open(p).read().rstrip('\n')
    return t.split('\n%%\n') if '\n%%\n' in t else t.splitlines()

ap = argparse.ArgumentParser(); ap.add_argument('unit'); ap.add_argument('template'); ap.add_argument('lists', nargs='+')
ap.add_argument('--seed', type=int, default=0); ap.add_argument('--iters', type=int, default=3000); ap.add_argument('--out', default='.')
a = ap.parse_args()
R = dis(f'{probe.ROOT}/build/GJXP51/obj/game/{a.unit}.o')
T = open(a.template).read(); L = [load(p) for p in a.lists]

def src(ls):
    s = T
    for i, l in enumerate(ls): s = s.replace(f'@@S{i+1}@@', '\n    '.join(l))
    return s

def score(ls):
    s = src(ls); o, _ = probe.compile_(a.unit, s)
    if not o: return -1, s
    C = dis(o)
    if C == R and probe.run(a.unit, s).splitlines()[-1].startswith('OK'): return 999, s
    return difflib.SequenceMatcher(None, R, C, autojunk=False).ratio() * 100 - abs(len(R) - len(C)), s

random.seed(a.seed); os.makedirs(a.out, exist_ok=True)
best, _ = score(L); print('start', round(best, 2), flush=True)
for it in range(a.iters):
    ls = [l[:] for l in L]; c = random.choice([l for l in ls if len(l) > 1])
    i, j = random.sample(range(len(c)), 2)
    if random.random() < .5: c[i], c[j] = c[j], c[i]
    else: c.insert(j, c.pop(i))
    sc, s = score(ls)
    if sc == 999:
        print('MATCH', flush=True); open(f'{a.out}/match_{a.seed}.cpp', 'w').write(s); break
    if sc >= best:
        if sc > best: print(it, round(sc, 2), flush=True); open(f'{a.out}/best_{a.seed}.cpp', 'w').write(s)
        best, L = sc, ls
print('final', round(best, 2))
