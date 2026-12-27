#!/usr/bin/env python3
"""Naming-phase figures for the dashboard and the README.

A function is "named" when config/GJXP51/symbols.txt does not call it fn_XXXXXXXX any more.
Where a name comes from is read from tools/names/names.tsv (see the naming plan in
analysis-notes/sessions/2026-12-25-naming-phase.md). A named function that is not in that
table had its name before the naming phase.
"""
import csv
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SYMBOLS = ROOT / "config/GJXP51/symbols.txt"
NAMES = ROOT / "tools/names/names.tsv"
ORIGINAL_FILES = ROOT / "tools/names/source_files.tsv"

SYMBOL_RE = re.compile(r"^(\S+) = \.?\w+:0x([0-9A-Fa-f]{8});.*\btype:(function|object)\b")
ADDRESS_NAME = re.compile(r"^(fn|lbl|jumptable|gap)_(0x)?[0-9A-Fa-f_]+$")  # also fn_0x8022108C

# (step numbers of the plan, title, state). Change the state here when a step starts or ends.
STEPS = [
    ("1–2", "Rename tool and known names", "done"),
    ("3–4", "Names from the PS2 build, by area", "done"),
    ("5a", "Classes and fields", "current"),
    ("5b", "Data values", "done"),
    ("6", "Source files", "done"),
    ("7", "Descriptive names for the rest", "done"),
]


def parse_symbols(text):
    """[(address, name, kind)] with kind "function" or "object"."""
    out = []
    for line in text.splitlines():
        match = SYMBOL_RE.match(line)
        if match:
            out.append((int(match[2], 16), match[1], match[3]))
    return out


def parse_names(text):
    """{address: row} of names.tsv."""
    return {int(row["address"], 16): row for row in csv.DictReader(text.splitlines(), delimiter="\t")
            if row.get("address")}


def readable(symbol):
    """SetHideTime__6CActorFf -> CActor::SetHideTime. Other forms are returned unchanged."""
    match = re.match(r"^(\w+?)__(\d+)(\w+)$", symbol)
    if not match or len(match[3]) < int(match[2]):
        return symbol
    owner = match[3][:int(match[2])]
    method = {"__ct": owner, "__dt": "~" + owner}.get(match[1], match[1])
    return owner + "::" + method


def measure(symbols, names, spans, sources=()):
    """spans: [(number, start, end, title)]. sources: base names of the game source files."""
    functions = [(a, n) for a, n, kind in symbols if kind == "function"]
    objects = [n for _, n, kind in symbols if kind == "object"]
    counts = {"before": 0, "ps2": 0, "inferred": 0, "other": 0}
    areas = {number: {"number": number, "title": title, "named": 0, "total": 0} for number, _, _, title in spans}
    areas[0] = {"number": 0, "title": "SDK, libraries and code between the spans", "named": 0, "total": 0}
    rows = []
    for address, name in functions:
        area = next((n for n, lo, hi, _ in spans if lo <= address < hi), 0)
        areas[area]["total"] += 1
        if ADDRESS_NAME.match(name):
            continue
        areas[area]["named"] += 1
        row = names.get(address)
        if row is None:
            counts["before"] += 1
            continue
        counts[{"PS2": "ps2", "INFERRED": "inferred"}.get(row["evidence"], "other")] += 1
        rows.append({"address": "0x{:08X}".format(address), "symbol": name, "name": readable(name),
                     "evidence": row["evidence"], "confidence": row["confidence"],
                     "date": row.get("date", ""), "note": row.get("note", ""), "span": area})
    files = list(sources)
    return {
        "total": len(functions), "named": sum(counts.values()), "counts": counts,
        "areas": [areas[k] for k in sorted(areas, key=lambda n: (n == 0, n)) if areas[k]["total"]],
        "objects_total": len(objects), "objects_named": sum(1 for n in objects if not ADDRESS_NAME.match(n)),
        "files_total": len(files), "files_named": sum(1 for n in files if not re.match(r"fn_[0-9a-fA-F]{8}", n)),
        "rows": rows,
    }


def measure_files(text):
    """The original source files, from source_files.tsv. "whole": one source file here, "joined": with its own name too,
    "rename": with our name, "border": in pieces, and nothing shows where the original file began or ended."""
    actions = [row["action"] for row in csv.DictReader(text.splitlines(), delimiter="\t")]
    joined, rename = actions.count("done"), actions.count("rename")
    return {"total": len(actions), "whole": joined + rename, "joined": joined, "rename": rename,
            "join": actions.count("join"), "split": actions.count("split first"),
            "border": actions.count("border unknown")}


def read_files():
    return measure_files(ORIGINAL_FILES.read_text(encoding="utf-8"))


def read_naming(spans, sources=()):
    names = parse_names(NAMES.read_text(encoding="utf-8")) if NAMES.is_file() else {}
    return measure(parse_symbols(SYMBOLS.read_text(encoding="utf-8")), names, spans, sources)
