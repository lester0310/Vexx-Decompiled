#!/usr/bin/env python3
"""Mark the functions whose name was not recovered with a comment in the source.

A port should not take such a name for the one of the original developers. The rows of
tools/names/names.tsv with the evidence INFERRED decide: each gets one line directly above
the function definition, always with the same words, so that a search finds them all:

    // Name INFERRED (not recovered): class from the PS2 build, method name is ours.
    // Name from the official library, identified by use; not in the PS2 symbols.

Do not write or edit these lines by hand. rename.py updates them after each rename: the line
goes away when a function gets its recovered name. The start-up code of a file (`__sinit_*`,
`_GLOBAL_*`) gets no line: the compiler makes it, so the source has no function for it.

    python3 tools/names/mark_inferred.py            # report what is missing or out of date
    python3 tools/names/mark_inferred.py --write
"""
import argparse
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mangle  # noqa: E402
import rename  # noqa: E402

LIBRARY = "// Name from the official library, identified by use; not in the PS2 symbols."
INFERRED = "// Name INFERRED (not recovered): "
STARTUP = re.compile(r"__sinit_\w+_cpp$|_GLOBAL__[ID]_\w+_cpp$|__tcf_\d+_\w+_cpp$")  # made by the compiler, no function in the source
MARK = re.compile(r"[ \t]*(?:%s[^\n]*|%s)\n" % (re.escape(INFERRED), re.escape(LIBRARY)))
# The head of a function definition: its name, parameters, and what may stand before the body.
HEAD = re.compile(
    r"^(?![ \t]*(?://|#|\*|return\b|else\b|if\b|for\b|while\b|switch\b))"
    r"(?P<before>[^\n;{}()=]*?)(?P<name>(?:\w+(?:<[^\n;{}()=]*>)?::)*(?:~?\w+|operator[ ]*(?:new|delete|[^\s\w(]+)))"
    r"[ ]*\((?P<params>[^;{}]*?)\)[ \t\n]*(?:const\b[ \t\n]*)?(?::[^;{}]*)?\{", re.M)

ASSEMBLY = re.compile(r'^(?:__asm__|asm)\([ \t]*\n(?:[^\n]*\n){0,2}?[ \t]*"\.globl (?P<name>\w+)', re.M)
NO_SOURCE = {"0x80003200", "0x8000326C"}  # start code in .init: no unit has a source for it
# A line that is only the call of a macro, such as DESTRUCTOR(CVexxYabuCinemaAI) or DEFINE_RESOURCE_READ(name, mode)
MACRO = re.compile(r"^(?P<macro>[A-Z][A-Z0-9_]+)\((?P<args>[^;{}()\n]*)\)$", re.M)
ADDRESS = re.compile(r"0x8[0-9A-Fa-f]{7}")


# A destructor with its body in the class
IN_CLASS_DESTRUCTOR = re.compile(r"^ +virtual ~(?P<name>\w+)\(\) \{", re.M)


def comment(row):
    """The text for an INFERRED row, from its note."""
    note = row["note"]
    if note.startswith("library function"):
        return LIBRARY
    if note.startswith("override:"):
        return INFERRED + "method from the method table; the PS2 build has it only in the base class."
    if note.startswith("class is in the PS2 build") or "class is in the PS2 build" in note:
        return INFERRED + "class from the PS2 build, method name is ours."
    if note.startswith("class and method are in the PS2 build"):
        return INFERRED + "class and method from the PS2 build, argument types are ours."
    return INFERRED + "describes what the code does."


def without_arguments(name):
    """`List<A::B>::Node` -> `List::Node`"""
    while re.search(r"<[^<>]*>", name):
        name = re.sub(r"<[^<>]*>", "", name)
    return name


def source_names(name):
    """How a definition of this function can be written: the symbol itself or a C++ function."""
    names = {rename.safe(name)}
    klass, method = mangle.split(name)
    if klass is None:
        return names | {"__ieee754_" + name}  # newlib's sources of log, log10 and fmod
    if not klass:
        return names | {method}
    last = without_arguments(mangle.readable(klass)).split("::")[-1]
    special = {"__ct": last, "__dt": "~" + last, "__nw": "operator new", "__dl": "operator delete", "__vd": "operator delete[]",
               "__as": "operator=", "__eq": "operator==", "__ne": "operator!="}
    return names | {last + "::" + special.get(method, method)}


def definitions(texts):
    """Map a written name -> [(path, offset of the line, number of parameters)]."""
    found = {}
    for path, text in texts.items():
        for m in MACRO.finditer(text):  # a macro can define the functions that it gets as arguments
            for word in re.findall(r"\w+", m["args"]):
                name = "%s::~%s" % (word, word) if m["macro"] == "DESTRUCTOR" else word
                found.setdefault(name, []).append((path, m.start(), None))
        text = MACRO.sub(lambda m: " " * len(m[0]), text)  # else the next head starts here
        for m in HEAD.finditer(text):
            name = re.sub(r"operator +(?=\W)", "operator", re.sub(r" +", " ", m["name"]))
            params = re.sub(r"<[^<>]*>|\([^()]*\)", "", m["params"]).strip()
            count = 0 if params in ("", "void") else params.count(",") + 1
            start = m.start()
            above = re.search(r"(?:^|\n)([A-Za-z_][\w *]*)\n$", text[max(0, start - 80):start])
            if above and not m["before"].strip():  # the return type has a line of its own
                start -= len(above[1]) + 1
            found.setdefault("::".join(without_arguments(name).split("::")[-2:]), []).append((path, start, count))
        for m in IN_CLASS_DESTRUCTOR.finditer(text):
            found.setdefault("%s::~%s" % (m["name"], m["name"]), []).append((path, m.start(), 0))
        for m in ASSEMBLY.finditer(text):
            found.setdefault(m["name"], []).append((path, m.start(), None))
    return found


def place(row, found, texts, objects, spelled):
    """Return the possible definitions of the row as a sorted list of (path, offset)."""
    name, address = row["name"], row["address"]
    written = source_names(name)
    for own in spelled.get(name, ()):  # our source can call it something else: see its pair
        try:
            written |= source_names(mangle.convert(own))
        except mangle.Unsupported:
            written.add(own)
    hits = [h for n in sorted(written) for h in found.get(n, ())]
    if not hits:  # a method with its body in the class
        hits = [h for n in sorted(written) if "::" in n for h in found.get(n.split("::")[-1], ())]
    if len(hits) > 1:  # the address in the comment above it, then the file with the pair, then the parameters
        near = [h for h in hits if (ADDRESS.findall(texts[h[0]][max(0, h[1] - 600):h[1]]) or [""])[-1].lower() == address.lower()]
        hits = near or hits
    if len(hits) > 1:
        hits = [h for h in hits if h[0].stem + ".o" in objects.get(name, ())] or hits
    if len(hits) > 1:
        klass, _ = mangle.split(name)
        count = mangle.parameters(name)
        hits = [h for h in hits if count is not None and h[2] in (count, count - bool(klass))] or hits
    if len(hits) > 1:  # the symbol itself, not a second definition for other platforms
        hits = [h for h in hits if h in found.get(rename.safe(name), ())] or hits
    return sorted({h[:2] for h in hits})


def update(rows, texts, fixups):
    """Return ({path: new text}, [names without a single definition]). Only marker lines differ."""
    objects, spelled = {}, {}
    for obj, entries in fixups.items():
        for entry in entries:
            objects.setdefault(entry[1], set()).add(obj)
            spelled.setdefault(entry[1], set()).add(entry[0])
    clean = {path: MARK.sub("", text) if "// Name " in text else text for path, text in texts.items()}
    found = definitions(clean)
    lines, lost, groups = {}, [], {}
    for row in sorted(rows, key=lambda r: r["address"]):
        if row["evidence"] == "INFERRED" and not STARTUP.match(row["name"]) and row["address"] not in NO_SOURCE:
            groups.setdefault(tuple(place(row, found, clean, objects, spelled)), []).append(row)
    for spots, group in groups.items():
        if len(spots) == len(group):  # as many overloads as definitions: they stand in the order of the addresses
            for spot, row in zip(spots, group):
                lines.setdefault(spot[0], []).append((spot[1], comment(row)))
        else:
            lost += ["%s %s" % (row["address"], row["name"]) for row in group]
    new = {}
    for path, text in clean.items():
        for at, line in sorted(lines.get(path, ()), reverse=True):
            indent = re.match(r"[ \t]*", text[at:])[0]
            ending = "\r\n" if "\r\n" in text else "\n"
            text = text[:at] + indent + line + ending + text[at:]
        if text != texts[path]:
            new[path] = text
    return new, lost


def run(root, write=False):
    texts = {p: rename.read(p) for p in sorted((root / "src").rglob("*")) if p.suffix in rename.SUFFIXES}
    new, lost = update(rename.read_names(root / rename.NAMES), texts, json.loads(rename.read(root / rename.FIXUPS)))
    if write:
        for path, text in new.items():
            path.write_bytes(text.encode("utf-8", "surrogateescape"))
    return new, lost


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--root", type=Path, default=rename.ROOT)
    a = ap.parse_args()
    new, lost = run(a.root.resolve(), a.write)
    for path in new:
        print("%s %s" % ("updated" if a.write else "out of date:", path.relative_to(a.root.resolve())))
    for name in lost:
        print("no single definition found: " + name)
    return 1 if lost or new and not a.write else 0


if __name__ == "__main__":
    sys.exit(main())
