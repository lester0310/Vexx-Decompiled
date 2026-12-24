"""Runs draft.py on every incomplete unit, four at a time, and adds up the results."""
import json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

LIMIT = 90  # seconds for one unit


def units():
    report = json.load(open('build/GJXP51/report.json'))
    for u in report['units']:
        name = u['name'].split('/')[-1]
        if u.get('metadata', {}).get('complete') or not os.path.exists(f'src/game/{name}.cpp'):
            continue
        if any(f.get('fuzzy_match_percent', 0) < 100 for f in u.get('functions', [])):
            yield name


def run(unit):
    log = f'build/draft/{unit}.log'
    with open(log, 'w') as out:
        try:
            subprocess.run([sys.executable, 'tools/draft/draft.py', unit], stdout=out, stderr=out, timeout=LIMIT)
        except subprocess.TimeoutExpired:
            return unit, None
    found = re.findall(r'done before (\d+) match now \d+ union (\d+)', open(log).read())
    return unit, (int(found[-1][0]), int(found[-1][1])) if found else None


def run_all():
    # the first run builds the shared table of argument registers
    from translate import SIG  # noqa: F401
    with ThreadPoolExecutor(4) as pool:
        results = list(pool.map(run, units()))
    new = 0
    for unit, r in results:
        if r is None:
            print(f'{unit}: no result, see build/draft/{unit}.log')
            continue
        new += r[1] - r[0]
        print(f'{unit}: {r[0]} -> {r[1]}')
    print('new functions:', new)
    return 1 if any(r is None for _, r in results) else 0
