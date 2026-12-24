#!/usr/bin/env python3
"""Try another declared return type for each function that a near match calls.

usage: python3 tools/search/flip_returns.py UNIT [MAX]
A helper that returns a value in retail but is declared `void` here changes the order in which arguments are loaded.
For every open function with at most MAX (15) different instructions, each `void NAME(...);` it calls is declared `int` in turn,
and each `int` or pointer one `void`. Prints the variants that come closer. Then find out what the helper really returns.
"""
import difflib, os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, 'tools/draft')
import score
u = sys.argv[1]; limit = int(sys.argv[2]) if len(sys.argv) > 2 else 15
source = f'src/game/{u}.cpp'; obj = f'build/GJXP51/src/game/{u}.o'
text = open(source).read()
command = subprocess.run(['ninja', '-t', 'commands', obj], capture_output=True, text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
norm = lambda q: [re.sub(r'(lis r\d+),-32\d+', r'\1,K', re.sub(r'@\d+', '@', str(x))) for x in q]
retail = {k: norm(v) for k, v in score.score(f'build/GJXP51/obj/game/{u}.o').items()}
def distance(a, b):
    return sum(max(j - i, l - k) for t, i, j, k, l in difflib.SequenceMatcher(None, a, b, False).get_opcodes() if t != 'equal')
def compile_text(name, body):
    d = tempfile.mkdtemp(dir='build/tmp'); o = f'{d}/{u}.o'; c = f'src/game/zz_{os.path.basename(d)}.cpp'
    open(c, 'w').write(body)
    try:
        subprocess.run(command.replace(obj, o).replace(source, c), shell=True, capture_output=True)
        return name, ({k: norm(v) for k, v in score.score(o).items()} if os.path.exists(o) else None)
    finally:
        for f in [c] + [f'{d}/{x}' for x in os.listdir(d)]: os.remove(f)
        os.rmdir(d)
_, base = compile_text('base', text)
near = {f: distance(q, base.get(f, [])) for f, q in retail.items()}
near = {f: n for f, n in near.items() if 0 < n <= limit}
dump = subprocess.run(['build/binutils/powerpc-eabi-objdump', '-dr', f'build/GJXP51/obj/game/{u}.o'], capture_output=True, text=True).stdout
calls = set(); f = None
for l in dump.split('\n'):
    m = re.match(r'[0-9a-f]+ <(.*)>:', l)
    if m: f = m[1]
    m = re.search(r'R_PPC_REL24\s+(\S+)', l)
    if m and f in near: calls.add(m[1])
variants = {}
for name in calls:
    for m in re.finditer(r'(?m)^( *(?:extern (?:"C" )?|static )?)(void|int|bool|\w+ ?\*)( *)(' + re.escape(name) + r'\([^;{]*\)[^;{]*;)', text):
        new = 'int ' if m[2] == 'void' else 'void '
        body = text[:m.start()] + m[1] + new + m[4] + text[m.end():]
        if re.search(r'(?m)^void ' + re.escape(name) + r'\([^;]*\{', body) and m[2] == 'void':
            body = re.sub(r'(?m)^void (' + re.escape(name) + r'\([^;]*\{)', r'int \1', body)
        variants[name + ' -> ' + new] = body
print('near', near, '|', len(variants), 'variants')
with ThreadPoolExecutor(3) as pool:
    for name, r in pool.map(lambda a: compile_text(*a), variants.items()):
        if r is None: continue
        better = {f: distance(retail[f], r.get(f, [])) for f in near}
        better = {f: (near[f], n) for f, n in better.items() if n < near[f]}
        if better: print(name, better)
