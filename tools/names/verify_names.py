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
    python3 tools/names/verify_names.py --suggest           # what the matcher finds, graded
"""
import argparse
import collections
import csv
import random
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mangle  # noqa: E402
import match_ps2_gc_functions as matcher  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
NAMES = ROOT / "tools/names/names.tsv"
REJECTED = ROOT / "tools/names/rejected.tsv"  # suggestions that were read and turned down: address, name, date, reason


def shared(a, b):
    return sum((a & b).values())


def near(a, b):
    """True when the order of the shared items is mostly the same."""
    common = [x for x in a if x in b]
    places = [b.index(x) for x in common]
    good = sum(x < y for x, y in zip(places, places[1:]))
    return len(places) < 3 or good >= (len(places) - 1) / 2


def other_numbers(a, b):
    """True when both sides use float constants of their own and share none."""
    a, b = ({float(k[1:]) for k in side if k[0] == "F"} - {0.0, 1.0, -1.0, 2.0, 0.5} for side in (a, b))
    return bool(a and b) and not any(abs(x - y) <= 2e-3 * abs(x) for x in a for y in b)


def allocates(side, i):
    """True when the function first calls operator new."""
    return bool(side.calls[i]) and side.f[side.calls[i][0]][2].startswith(("__nw__", "__builtin_new"))


def judge(method, gc, ps2, klass="none", more_parameters=False, makes_object=False):
    """How far to trust a suggestion of the matcher: strong, fair or weak.

    `method` is the pass that made it, `klass` says whether the source calls the class of `self`
    the "same", an "other" one, or "none" is known. `more_parameters`: our function takes more than the
    name allows. The GameCube version can have a new one, so methods with other proof stay. Measured on 2026-12-25 with hidden names
    (6 runs, no name of this step as a fixed point): strong 708 of 710 right, fair 369 of 370,
    weak 90%. Only strong and fair ones are good enough to use.
    """
    texts = set(gc["strings"]) & set(ps2["strings"])
    ratio = gc["size"] / max(1, ps2["size"])
    weak_pass = method in ("caller-order", "fingerprint", "order-aligned")
    if weak_pass and gc["callers"] and ps2["callers"] and not set(gc["callers"]) & set(ps2["callers"]):
        return "weak"
    # Neighbours of one family (the particle formulas) differ only in their numbers.
    if not texts and len(set(gc["callees"]) & set(ps2["callees"])) < 2 and other_numbers(gc["constants"], ps2["constants"]):
        return "weak"
    if klass == "other" or more_parameters and method not in ("table", "vtable", "string"):
        return "weak"
    if gc["strings"] and ps2["strings"] and not texts:
        return "weak"
    # A shared global is good proof for a constructor or destructor (`makes_object`): it is their method table.
    if method in ("table", "vtable", "string-list") or method == "global" and makes_object:
        return "strong" if 0.4 <= ratio <= 2.5 else "fair"
    if not 0.55 <= ratio <= 1.8:
        return "weak"
    points = 2.0 if texts else 0.0
    for kind, two, one, loss in (("callees", 2, 1, 0.5), ("callers", 1, 0.5, 0.4)):
        a, b = set(gc[kind]), set(ps2[kind])
        same, most = len(a & b), max(len(a), len(b))
        if same and same / most >= 0.75:
            points += two if same >= 2 else one
        elif most >= 2 and same / most < loss:
            points -= 1
    low = min(sum(gc["constants"].values()), sum(ps2["constants"].values()))
    if low >= 4:
        part = shared(gc["constants"], ps2["constants"]) / low
        points += 2 if part >= 0.7 and low >= 6 else 1 if part >= 0.5 else 0 if part >= 0.3 else -1.5
    points += 0.5 * (0.8 <= ratio <= 1.25) + (klass == "same") - 1.5 * weak_pass
    return "strong" if points >= 3 else "fair" if points >= 2 else "weak"


def source_classes(root):
    """Map a function to the class of its `self` parameter in our sources."""
    head = re.compile(r"\b(\w+)\s*\(\s*(?:const\s+)?((?:\w+::)*\w+)\s*(?:const\s*)?\*\s*(?:const\s+)?self\b[^;{)]*\)\s*\{")
    found = {}
    for path in sorted((root / "src").rglob("*.cpp")):
        text = re.sub(r"//[^\n]*|/\*.*?\*/", " ", path.read_text(errors="replace"), flags=re.S)
        for m in head.finditer(text):
            found.setdefault(m[1], m[2].split("::")[-1])
    return found


def source_parameters(root):
    """Map a function to the number of parameters in our sources."""
    head = re.compile(r"(?:^|\n)[^\n;/#=]*?\b(\w+)\s*\(([^;{}]*?)\)\s*(?:const\s*)?\{")
    found = {}
    for path in sorted((root / "src").rglob("*.cpp")):
        text = re.sub(r"//[^\n]*|/\*.*?\*/", " ", path.read_text(errors="replace"), flags=re.S)
        for m in head.finditer(text):
            inside = re.sub(r"<[^<>]*>|\([^()]*\)", "", m[2]).strip()
            found.setdefault(m[1], 0 if inside in ("", "void") else inside.count(",") + 1)
    return found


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


def slot_conflicts(tables, names):
    """Find names that cannot be right, from the GameCube method tables alone.

    Two tables that share a function in slot n belong to related classes, so their slots up to n mean the same
    method. Return [(slot, name, name)] for the slots where the names say two different methods.
    `names` maps a function to its name; functions without a name are left out.
    """
    def method(x):
        name = names.get(x)
        if name is None or matcher.UNK.match(name):
            return None
        return name.split("::")[-1] if "::" in name else mangle.split(name)[1] if mangle.split(name)[0] else None

    # Every class without a body for a method has the same placeholder there, so it says nothing.
    slots = collections.defaultdict(set)
    for table in tables:
        for i, x in enumerate(table):
            slots[x].add(i)
    where = collections.defaultdict(list)
    for t, table in enumerate(tables):
        for i, x in enumerate(table):
            if x is not None and len(slots[x]) == 1:
                where[i, x].append(t)
    last = {}  # pair of tables -> the last slot that they share
    for (i, _), users in where.items():
        for a in range(len(users)):
            for b in users[a + 1:]:
                last[users[a], b] = max(i, last.get((users[a], b), -1))
    found = set()
    for (a, b), end in last.items():
        for i in range(end):
            x, y = tables[a][i], tables[b][i]
            if x != y and x is not None and y is not None:
                m, n = method(x), method(y)
                if m and n and m != n:
                    found.add((i,) + tuple(sorted((names[x], names[y]))))
    return sorted(found)


def named_tables():
    """The GameCube method tables, and the names of all functions."""
    symbols = ROOT / "config/GJXP51/symbols.txt"
    dol, _ = matcher.load_dol(ROOT / "orig/GJXP51/sys/main.dol")
    side = type("Side", (), {})()
    functions = matcher.read_gc_syms(symbols)
    side.addr = {address: i for i, (address, _, _) in enumerate(functions)}
    return matcher.gc_method_tables(symbols, dol, side), {i: f[2] for i, f in enumerate(functions)}


def suggestions():
    """Yield (address, old name, new name, method, trust, reason) for every function without a recovered name:
    `fn_...`, or an INFERRED row of names.tsv, which a real name should replace. The rows of rejected.tsv are left out."""
    inferred = set()
    if NAMES.exists():
        with open(NAMES, newline="") as f:
            inferred = {int(r["address"], 16) for r in csv.DictReader(f, delimiter="\t") if r["evidence"] == "INFERRED"}
    rejected = set()
    if REJECTED.exists():
        with open(REJECTED, newline="") as f:
            rejected = {(int(r["address"], 16), r["name"]) for r in csv.DictReader(f, delimiter="\t")}
    images = Images()
    gc, ps2 = images.gc, images.ps2
    dol, _ = matcher.load_dol(ROOT / "orig/GJXP51/sys/main.dol")
    elf = ROOT / "tools/ref/vexx_ps2/XXXX_123.45_PS2"
    symbols = ROOT / "config/GJXP51/symbols.txt"
    gc.methods = matcher.gc_method_tables(symbols, dol, gc)
    ps2.methods = matcher.ps2_method_tables(elf, matcher.load_elf(elf), ps2)
    pairs = matcher.match(gc, ps2, seeds=matcher.known_names(gc, ps2).items())
    classes = source_classes(ROOT)
    parameters = source_parameters(ROOT)
    ours = set()
    for _, _, name in ps2.f:
        klass, _ = mangle.split(name)
        if klass:
            ours.add(mangle.readable(klass).split("::")[-1])
    # Callers and callees count as equal when they are a pair, also when one has no name yet.
    label_gc = {g: p for g, (p, _) in pairs.items()}
    label_ps2 = {p: p for p in label_gc.values()}
    gc_tables, ps2_tables = matcher.in_tables(gc), matcher.in_tables(ps2)
    for g, (p, method) in sorted(pairs.items()):
        address, _, old = gc.f[g]
        name = ps2.f[p][2]
        if (address, name) in rejected or name == old or not matcher.UNK.match(old) and address not in inferred:
            continue
        klass, _ = mangle.split(name)
        self_class = classes.get(old)
        relation = "none"
        if klass and self_class in ours:
            relation = "same" if mangle.readable(klass).split("::")[-1] == self_class else "other"
        # GCC gives a destructor a hidden parameter; the count of a name is None when it is not mangled.
        allowed = mangle.parameters(name)
        extra = allowed is not None and parameters.get(old, 0) > allowed + name.startswith("__dt__")
        a, b = describe(gc, g, label_gc), describe(ps2, p, label_ps2)
        trust = judge(method, a, b, relation, extra, name.startswith(("__ct__", "__dt__")))
        if name.startswith("__ct__") and allocates(gc, g) and not allocates(ps2, p):
            trust = "weak"  # a factory (Make...) with the constructor inlined
        if matcher.inherited_differently(g, p, gc_tables, ps2_tables):
            trust = "weak"  # an override that shows the name of the base class
        yield address, old, name, method, trust, compare(a, b)[1]


def describe(side, i, labels):
    def named(items):
        return list(dict.fromkeys(labels[j] for j in items if j in labels))

    return dict(size=side.f[i][1], strings=side.strs[i], callees=named(side.calls[i]),
                callers=named(side.callers.get(i, [])), constants=side.feat[i][0])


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
    ap.add_argument("--slots", action="store_true", help="names that contradict the method tables of the game")
    ap.add_argument("--suggest", action="store_true", help="run the matcher and print its suggestions with a grade of trust")
    a = ap.parse_args()
    if a.slots:
        for slot, one, two in slot_conflicts(*named_tables()):
            print("slot %d\t%s\t%s" % (slot, one, two))
        return 0
    if a.suggest:
        for address, old, name, method, trust, why in suggestions():
            print("0x%08X\t%s\t%s\t%s\t%s\t%s" % (address, trust, method, old, name, why))
        return 0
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
