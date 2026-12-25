#!/usr/bin/env python3
"""Check a suggested PS2 name against the code: do the two functions do the same?

For each name it finds the PS2 function and compares, in both directions of the call graph,
the names of the functions that they call and that call them, plus texts, constants, field
offsets and size. The grade says how well the code supports the name:

    agrees   distinctive evidence on both sides matches
    unclear  too little to compare (most small functions), or mixed evidence
    differs  both sides have evidence, and it does not match
    absent   the PS2 build has no function with this name

It is a check, not a proof. "unclear" needs reading, and small copies of the same template
function look alike. --measure prints how often the grade is right: for known pairs, and for
known functions with a wrong partner of the same size.

    python3 tools/names/verify_names.py                     # grade the rows of names.tsv
    python3 tools/names/verify_names.py 0x800BC8E4 SetHideTime__6CActorFf
    python3 tools/names/verify_names.py --measure
"""
import argparse
import collections
import csv
import random
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match_ps2_gc_functions as matcher  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
NAMES = ROOT / "tools/names/names.tsv"


def shared(a, b):
    return sum((a & b).values())


def near(a, b):
    """True when the order of the shared items is mostly the same."""
    common = [x for x in a if x in b]
    places = [b.index(x) for x in common]
    good = sum(x < y for x, y in zip(places, places[1:]))
    return len(places) < 3 or good >= (len(places) - 1) / 2


def compare(gc, ps2):
    """Grade two descriptions: dicts with size, strings, callees, callers, constants."""
    points, against, why = 0.0, 0.0, []
    strings = set(gc["strings"]) & set(ps2["strings"])
    if strings:
        points += 3
        why.append("%d texts" % len(strings))
    elif gc["strings"] and ps2["strings"]:
        against += 1.5
        why.append("other texts")
    for kind, weight in (("callees", 1.0), ("callers", 1.5)):
        a, b = gc[kind], ps2[kind]
        same = [x for x in a if x in b]
        if same:
            points += weight * min(3, len(same)) * (1 if near(a, b) else 0.5)
            why.append("%d of %d %s" % (len(same), min(len(a), len(b)), kind))
        elif len(a) >= 2 and len(b) >= 2:
            against += 1.5 if kind == "callees" else 1
            why.append("other " + kind)
    a, b = gc["constants"], ps2["constants"]
    low = min(sum(a.values()), sum(b.values()))
    if low >= 3:
        part = shared(a, b) / low
        why.append("%d%% of %d constants" % (100 * part, low))
        if part >= 0.6:
            points += 1 + min(2, low / 10)
        elif part < 0.25:
            against += 1.5
    ratio = gc["size"] / max(1, ps2["size"])
    if not 0.4 <= ratio <= 2.5:
        against += 1.5
        why.append("size %.1f" % ratio)
    if points >= 2 and points > 1.5 * against:
        return "agrees", ", ".join(why)
    if against >= 1.5 and points < against:
        return "differs", ", ".join(why)
    return "unclear", ", ".join(why) or "nothing to compare"


class Images:
    def __init__(self, names=None):
        """`names` maps an address to a name that symbols.txt does not have yet."""
        names = names or {}
        dol, _ = matcher.load_dol(ROOT / "orig/GJXP51/sys/main.dol")
        dol.gp = None
        table = [(a, s, names.get(a, n)) for a, s, n in matcher.read_gc_syms(ROOT / "config/GJXP51/symbols.txt")]
        self.gc = matcher.Side(table, dol, matcher.scan_ppc)
        self.ps2 = matcher.Side(matcher.read_ps2(ROOT / "analysis-notes/runs/root-data/vexx_ps2_funcs.tsv"),
                                matcher.load_elf(ROOT / "tools/ref/vexx_ps2/XXXX_123.45_PS2"), matcher.scan_mips)
        self.index = collections.defaultdict(list)
        for i, (_, _, name) in enumerate(self.ps2.f):
            self.index[name].append(i)
        self.known = {n for _, _, n in self.gc.f if not matcher.UNK.match(n)} & set(self.index)

    def describe(self, side, i):
        def named(items):
            out = []
            for j in items:
                name = side.f[j][2]
                if name in self.known and name not in out:
                    out.append(name)
            return out

        return dict(size=side.f[i][1], strings=side.strs[i], callees=named(side.calls[i]),
                    callers=named(side.callers.get(i, [])), constants=side.feat[i][0])

    def grade(self, address, name):
        i = self.gc.addr.get(address)
        if i is None:
            return "absent", "no GameCube function at this address"
        partners = self.index.get(name, [])
        if not partners:
            return "absent", "not in the PS2 build"
        grades = [compare(self.describe(self.gc, i), self.describe(self.ps2, j)) for j in partners]
        return min(grades, key=lambda g: ["agrees", "unclear", "differs"].index(g[0]))


def measure(images):
    """Grade known pairs, then each known function with a wrong partner of nearly the same size."""
    pairs = [(i, images.index[n][0]) for i, (_, _, n) in enumerate(images.gc.f)
             if n in images.known and len(images.index[n]) == 1]
    order = sorted(range(len(images.ps2.f)), key=lambda j: images.ps2.f[j][1])
    place = {j: k for k, j in enumerate(order)}
    rng = random.Random(0)
    right, wrong = collections.Counter(), collections.Counter()
    for i, j in pairs:
        gc = images.describe(images.gc, i)
        right[compare(gc, images.describe(images.ps2, j))[0]] += 1
        k = min(len(order) - 1, max(0, place[j] + rng.choice([-1, 1]) * rng.randint(5, 40)))
        if order[k] != j:
            wrong[compare(gc, images.describe(images.ps2, order[k]))[0]] += 1
    return right, wrong


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("pair", nargs="*", metavar="ADDRESS NAME")
    ap.add_argument("--table", type=Path, default=NAMES)
    ap.add_argument("--measure", action="store_true")
    a = ap.parse_args()
    if a.pair and len(a.pair) != 2:
        ap.error("give one address and one name")
    if a.pair:
        rows = [dict(address=a.pair[0], name=a.pair[1])]
    elif a.table.exists():
        with open(a.table, newline="") as f:
            rows = [r for r in csv.DictReader(f, delimiter="\t")]
    else:
        rows = []
    if a.measure:
        for label, count in zip(("right partner", "wrong partner"), measure(Images())):
            total = sum(count.values())
            print("%s (%d): %s" % (label, total, ", ".join(
                "%s %.1f%%" % (g, 100 * count[g] / total) for g in ("agrees", "unclear", "differs"))))
        return 0
    images = Images({int(r["address"], 16): r["name"] for r in rows} if not a.pair else None)
    count = collections.Counter()
    for row in rows:
        grade, why = images.grade(int(row["address"], 16), row["name"])
        count[grade] += 1
        print("%s\t%s\t%s\t%s" % (row["address"], grade, row["name"], why))
    print(", ".join("%s %d" % c for c in count.most_common()), file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
