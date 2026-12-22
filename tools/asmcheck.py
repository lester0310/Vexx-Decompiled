#!/usr/bin/env python3
"""Count the machine instructions that inline asm contributes to a GCC-compiled unit.

usage: tools/asmcheck.py <unit> [<unit> ...]     e.g. game/x_string_resize
       tools/asmcheck.py --all                   every unit in build.ninja

Method:
Identifies asm("...") statements in C++ code (register pins `register ... asm("rN")` and symbol
aliases `extern ... __asm__("sym")` never emit code and are ignored).
Compiles the unit with -S to assembly and checks if any asm markers emit actual machine instructions.
CodeWarrior units (Dolphin SDK code) have no -S marker route, so every asm function, asm block
or asm statement in their source is counted instead; there are no pins or aliases to exempt.
Functions listed in ASM_EXCEPTIONS (docs/asm-exceptions.md) may contain exactly the number of asm
instructions recorded there; a different count, or asm in any other function, still fails.
Exit status 1 when any listed unit emits an instruction from asm that is not a recorded exception.
"""
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MARK = "@ASMCHECK@"
NOARG = {"blr", "nop", "sync", "isync", "eieio", "sc", "rfi"}
ASM_STMT = re.compile(r'(\b(?:__asm__|asm)\s*(?:volatile\s*|__volatile__\s*)?\(\s*)((?:"(?:[^"\\]|\\.)*"\s*)+)')
CW_ASM = re.compile(r"\b(?:asm|__asm__|__asm)\b")
LITERAL = re.compile(r'"((?:[^"\\]|\\.)*)"')

# Units that are known to be whole-function asm bodies
ASM_BODIED = {
    "src/game/AudioInstance.cpp",
    "src/game/bucket_core.cpp",
    "src/game/x_memcpy.cpp",
}

# Hand-written assembly in the original, approved per function: unit -> {function symbol: asm
# instructions in the compiled function}. Evidence and rules: docs/asm-exceptions.md.
ASM_EXCEPTIONS = {
    "src/game/x_math.cpp": {"x_asin__Ff": 11, "x_sqrt__Ff": 11, "x_1oversqrt__Ff": 6},
    "src/game/x_memory_heap.cpp": {"x_MemoryInit": 1},
}
# Directives that place raw words in the code, so they count as instructions.
DATA_IN_CODE = re.compile(r"\.(?:long|word|4byte|int)\b")
LABEL = re.compile(r"([A-Za-z_][\w$]*):")


def split_exceptions(src_rel, hits):
    """Return (hits that are not covered by a recorded exception, number that are)."""
    allowed = ASM_EXCEPTIONS.get(src_rel, {})
    counts = {}
    for _, _, fn in hits:
        counts[fn] = counts.get(fn, 0) + 1
    ok = {fn for fn, n in counts.items() if allowed.get(fn) == n}
    return [h for h in hits if h[2] not in ok], sum(counts[fn] for fn in ok)


def mark_source(src: str) -> str:
    def repl(m):
        lits = LITERAL.findall(m.group(2))
        tpl = "".join(lits)
        if not re.search(r"\s", tpl) and tpl.strip() not in NOARG:
            return m.group(0)  # Pin or alias
        line = src.count("\n", 0, m.start()) + 1
        mark = f"{MARK}{line}@"
        tpl = tpl.replace("\\n", "\\n" + mark)
        return f'{m.group(1)}"{mark}{tpl}"'

    return ASM_STMT.sub(repl, src)


_COMMANDS = None


def get_compile_commands():
    global _COMMANDS
    if _COMMANDS is None:
        out = subprocess.run(["ninja", "-t", "commands"], cwd=ROOT, capture_output=True, text=True).stdout
        _COMMANDS = {}
        for line in out.splitlines():
            m = re.search(r"-c\s+-o\s+(build/\S+\.o)\s+(src/\S+)", line)
            if m:
                _COMMANDS[m.group(2)] = line.split("&&")[0].strip()
                continue
            m = re.search(r"mwcceppc\.exe .*-c\s+(src/\S+)\s+-o\s", line)
            if m:
                _COMMANDS[m.group(1)] = line.split("&&")[0].strip()
    return _COMMANDS


def compile_cmd(src_path: str) -> str:
    cmd = get_compile_commands().get(src_path)
    if cmd is None:
        raise SystemExit(f"{src_path}: no compile command found in build.ninja")
    return cmd


def count_cw_asm(src: str) -> list:
    """Lines of a CodeWarrior source that use asm, ignoring comments and strings."""
    src = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), src, flags=re.S)
    src = LITERAL.sub('""', re.sub(r"//[^\n]*", "", src))
    return [src.count("\n", 0, m.start()) + 1 for m in CW_ASM.finditer(src)]


def check(src_rel: str) -> int:
    cmd = compile_cmd(src_rel)
    src_file = ROOT / src_rel
    if not src_file.exists():
        print(f"{src_rel} NOT-FOUND")
        return 1

    if "mwcceppc.exe" in cmd:
        lines = count_cw_asm(src_file.read_text(errors="replace"))
        print(f"{src_rel} {len(lines)}" + "".join(f"\n    line {n}: asm" for n in lines))
        return len(lines)

    tmp_src = src_file.with_name(".asmcheck_" + src_file.name)
    tmp_src.write_text(mark_source(src_file.read_text(errors="replace")))
    try:
        with tempfile.TemporaryDirectory(prefix="asmcheck_") as tmp:
            s_file = Path(tmp) / "out.s"
            # Replace source and -c -o <obj> with -S -o <s_file>
            mod_cmd = cmd.replace(src_rel, str(tmp_src.relative_to(ROOT)))
            mod_cmd = re.sub(r"-c\s+-o\s+\S+", f"-S -o {s_file}", mod_cmd)
            # Remove -MMD if present
            mod_cmd = mod_cmd.replace("-MMD", "")

            rc = subprocess.run(mod_cmd, shell=True, cwd=ROOT, capture_output=True, text=True)
            if not s_file.exists():
                print(f"{src_rel} COMPILE-FAILED\n{rc.stderr[-1500:]}")
                return 1
            lines = s_file.read_text(errors="replace").splitlines()
    finally:
        tmp_src.unlink(missing_ok=True)

    hits = []
    function = None
    for ln in lines:
        if MARK not in ln:
            label = LABEL.match(ln)
            if label:
                function = label.group(1)
            continue
        line_num, text = ln.split(MARK, 1)[1].split("@", 1)
        for part in re.split(r"\s*;\s*|\\n", text.strip()):
            part = part.strip()
            if not part or (part.startswith(".") and not DATA_IN_CODE.match(part)) or part.startswith("#") or re.fullmatch(r"[\w.$]+:", part):
                continue
            hits.append((int(line_num), part, function))

    if src_rel in ASM_BODIED:
        print(f"{src_rel} {len(hits)} asm-bodied")
        return len(hits)

    hits, excepted = split_exceptions(src_rel, hits)
    note = f" ({excepted} more allowed by docs/asm-exceptions.md)" if excepted else ""
    print(f"{src_rel} {len(hits)} asm instructions{note}")
    for line_num, h, function in hits:
        print(f"    line {line_num:5d}: {h}  [{function}]")
    return len(hits)


def all_units():
    return sorted(get_compile_commands().keys())


def main(argv):
    with_bodied = "--with-asm-bodied" in argv
    argv = [a for a in argv if a != "--with-asm-bodied"]

    if not argv:
        print(__doc__)
        return 2

    if argv == ["--all"]:
        units = all_units()
    else:
        units = []
        for u in argv:
            u_clean = u if u.startswith("src/") else f"src/{u}"
            if not u_clean.endswith(".cpp") and not u_clean.endswith(".c"):
                u_clean += ".cpp"
            units.append(u_clean)

    total = 0
    for u in units:
        n = check(u)
        if u not in ASM_BODIED or with_bodied:
            total += n

    print(f"\nTOTAL asm instructions: {total}")
    return 1 if total else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
