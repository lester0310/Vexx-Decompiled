#!/usr/bin/env python3
"""Lint game source for fakematch patterns (docs/matching-method.md, section 3).

Adapted from the anti-cheat lint in lemiur/decomp-compat-kit's match_kit.py (MIT).
The rules are ours: invariants from AGENTS.md (no inline asm, no register pins)
and the fakematch table.

usage:
    python3 tools/lint_fakes.py                    # every Matching unit in configure.py
    python3 tools/lint_fakes.py game/<unit> ...    # named units
    python3 tools/lint_fakes.py --all-src          # every src/game/*.cpp and *.c

Blocking rules (exit status 1) break an AGENTS.md invariant or are fakes that
should never reach a match. Review rules are printed but do not fail the run:
they have legitimate uses that need a human look.
"""
import argparse
import re
import sys
from pathlib import Path

from asmcheck import ASM_EXCEPTIONS

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "src"
CONFIGURE = ROOT / "configure.py"

# Comments are removed first so that prose like "asm" in a comment is not flagged.
def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


# (name, blocking, regex, message)
RULES = [
    ("inline-asm", True,
     # A symbol alias (extern ... __asm__("sym")) names a symbol and emits nothing: allowed by AGENTS.md.
     # A register name ("r30") is a register pin, not a symbol, and is flagged here and by register-asm.
     re.compile(r"\b(__asm__|asm)\s*(volatile\s*)?\(\s*\"(?!(?![rf]\d+\")[A-Za-z_][\w.@$]*\"\s*\))"),
     "inline assembly: forbidden by AGENTS.md (symbol aliases like __asm__(\"sym\") are allowed)"),
    ("cw-asm-function", True,
     re.compile(r"\b(?:asm|__asm)\s+(?:volatile\s+)?[A-Za-z_{]|\basm\s*\{"),
     "CodeWarrior asm function or block: forbidden by AGENTS.md"),
    ("register-asm", True,
     re.compile(r"\bregister\b[^;]*\b(__asm__|asm)\s*\("),
     "register pinned with asm(\"rN\"): forbidden by AGENTS.md"),
    ("empty-asm-constraint", True,
     re.compile(r"asm\s*\(\s*\"\"\s*:"),
     "empty asm constraint: forbidden by AGENTS.md"),
    # Indented only: a file-scope variable shared with an interrupt handler really is volatile.
    ("volatile-local", True,
     re.compile(r"^[ \t]+(register\s+)?volatile\b[^;(]*\b[A-Za-z_]\w*\s*(=[^;]*)?;", re.M),
     "volatile local: a carrier to force a copy, not the original's type or call"),
    ("self-assign", True,
     re.compile(r"(?<![\w.>])([A-Za-z_][\w.\->\[\]]*)\s*=\s*\1\s*;"),
     "x = x: a statement that exists only to steer the compiler"),
    ("if-zero", True,
     re.compile(r"\bif\s*\(\s*(0|1)\s*\)"),
     "if (0) / if (1): a dead branch used as a barrier"),
    ("empty-block", True,
     re.compile(r"\b(if|else|for|while)\b[^{};]*\{\s*\}|\belse\s*\{\s*\}"),
     "empty control block: usually a scope or macro expansion that should be restored"),
    ("do-while-0", True,
     re.compile(r"do\s*\{[^{}]*\}\s*while\s*\(\s*0\s*\)\s*;"),
     "do { } while (0) in a body: restore the macro the original called"),
    ("arith-identity", True,
     re.compile(r"[^\w.]\s*\w+\s*(\+\s*0|\*\s*1)\s*[;),]"),
     "x + 0 or x * 1: a sequence point or width trick"),
    ("offset-cast", True,
     re.compile(r"\(\s*[\w\s]+\*+\s*\)\s*\(\s*[\w.\->]+\s*\)?\s*[+-]\s*(0x[0-9A-Fa-f]+|\d+)"),
     "pointer built from base + byte offset: use the struct member"),
    ("char-view", True,
     re.compile(r"\(\s*(unsigned\s+|signed\s+)?char\s*\*\s*\)\s*&?\s*[A-Za-z_]\w*\s*[+\[]"),
     "byte view of an object: use its fields (except file or allocator headers)"),
    ("placeholder-name", False,
     re.compile(r"\b(arg\d+|unk(_\w*|\d\w*)?|var(_\w*|\d+)|field_0x\w+|temp\d*|tmp\d*|t\d+|sp[0-9A-F]{2,}|pad\w*)\b"),
     "placeholder-style name: rename from its meaning, or keep if the original used it"),
    ("goto", False,
     re.compile(r"\bgoto\b"),
     "goto: fine for one cleanup label (goto fail); check it is not a block reorder"),
    ("padding-member", True,
     re.compile(r"\b\w*(pad|filler|gap|reserved)\w*\s*\[\s*0x[0-9A-Fa-f]{2,}\s*\]", re.I),
     "padding member that positions a field by offset"),
]


# Units whose asm pins or empty constraints are kept by decision (2026-12-18). They are
# not edited, so AGENTS.md's no-pin rule (new or edited source) does not require a change.
# Any other unit that gains a pin or constraint is still reported as BLOCK.
# Records: analysis-notes/units/<unit>/index.md, "Exception" sections.
LEGACY_PIN_EXCEPTIONS = {
    "collision_octree_load_faces", "fn_80193748", "fn_8019b670", "fn_8019e804",
    "fn_801a001c", "fn_801b2c84", "x_string_cstr_ctor", "x_string_reserve",
    "x_string_resize",
}
ASM_RULES = {"inline-asm", "register-asm", "empty-asm-constraint"}


def matching_units():
    text = CONFIGURE.read_text()
    return re.findall(r'Object\(Matching,\s*"(game/[^"]+\.c(?:pp)?)"', text)


def source_path(unit):
    """The source file of a unit: C++, or C for the SN library units."""
    if unit.endswith((".cpp", ".c")):
        return SRC / unit
    c_path = SRC / (unit + ".c")
    return c_path if c_path.is_file() else SRC / (unit + ".cpp")


def lint_file(path):
    raw = path.read_text(errors="replace")
    text = strip_comments(raw)
    findings = []
    legacy = path.stem in LEGACY_PIN_EXCEPTIONS
    for name, blocking, rx, message in RULES:
        if legacy and name in ASM_RULES:
            continue
        # asmcheck.py limits these units to the approved functions and instruction counts.
        if name in ("inline-asm", "cw-asm-function") and f"src/game/{path.name}" in ASM_EXCEPTIONS:
            continue
        for m in rx.finditer(text):
            line = text.count("\n", 0, m.start()) + 1
            snippet = raw.splitlines()[line - 1].strip()[:110] if line - 1 < len(raw.splitlines()) else ""
            findings.append((line, name, blocking, message, snippet))
    findings.sort()
    return findings


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("units", nargs="*", help="unit names such as game/fn_801ae710")
    ap.add_argument("--all-src", action="store_true", help="lint every src/game/*.cpp and *.c")
    args = ap.parse_args()

    if args.all_src:
        files = sorted(p for p in (SRC / "game").iterdir() if p.suffix in (".cpp", ".c"))
    elif args.units:
        files = [source_path(u) for u in args.units]
    else:
        files = [source_path(u) for u in matching_units()]

    blocking_total = review_total = 0
    units_with_blocking = 0
    for path in files:
        if not path.is_file():
            print(f"MISSING {path.relative_to(ROOT)}")
            continue
        findings = lint_file(path)
        if not findings:
            continue
        rel = path.relative_to(ROOT)
        if any(f[2] for f in findings):
            units_with_blocking += 1
        print(f"{rel}")
        for line, name, blocking, message, snippet in findings:
            tag = "BLOCK" if blocking else "review"
            print(f"  {tag} {line}: [{name}] {message}")
            print(f"      {snippet}")
            blocking_total += blocking
            review_total += not blocking

    checked = len(files)
    print(f"\nchecked {checked} files: {blocking_total} blocking, {review_total} review "
          f"({units_with_blocking} files with blocking findings)")
    return 1 if blocking_total else 0


if __name__ == "__main__":
    sys.exit(main())
