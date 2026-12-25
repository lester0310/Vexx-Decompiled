#!/usr/bin/env python3
"""Count the machine instructions that inline asm contributes to a GCC-compiled unit.

usage: tools/asmcheck.py <unit> [<unit> ...]     e.g. game/x_string_resize
       tools/asmcheck.py --all                   every unit in build.ninja

Method:
Identifies asm("...") statements in C++ code (register pins `register ... asm("rN")` and symbol
aliases `extern ... __asm__("sym")` never emit code and are ignored).
Compiles the unit with -S to assembly and checks if any asm markers emit actual machine instructions.
CodeWarrior units (Dolphin SDK code) have no -S marker route, so the instructions written in every
asm function and asm block of their source are counted instead, per function. Asm in any other form
cannot be counted and always fails.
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
    "src/game/bucket_core.cpp",
    "src/game/x_memcpy.cpp",
}

# Hand-written assembly in the original, approved per function: unit -> {function symbol: asm
# instructions in the compiled function}. Evidence and rules: docs/asm-exceptions.md.
ASM_EXCEPTIONS = {
    "src/game/skeleton.cpp": {"Evaluate__Q24Anim9CSkeletonCFP7matrix4RC7matrix4iPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamfPQ24Anim13CBoneOverride": 150},
    "src/game/x_math.cpp": {"x_asin__Ff": 11, "x_sqrt__Ff": 11, "x_1oversqrt__Ff": 6},
    "src/game/x_memory_heap.cpp": {"x_MemoryInit": 1},
    # Vertex skinning, approved by delegated decision on 2026-12-24
    "src/game/enemies_world_combat_tail.cpp": {
        "fn_80203208": 2,
        "fn_80203244": 70,
        "fn_802034D8": 130,
        "fn_802038C4": 205,
    },
    # Dolphin SDK, approved as a group on 2026-12-22
    "src/game/sdk_ai.cpp": {
        "fn_8014EB0C": 22,
    },
    "src/game/sdk_axfx_reverb.cpp": {
        "fn_8015025C": 237,
    },
    "src/game/sdk_db.cpp": {
        "fn_8002099C": 4,
    },
    "src/game/sdk_gx_transform.cpp": {
        "fn_8002EFB0": 13,
        "fn_8002EFE4": 13,
        "fn_8002F018": 9,
    },
    "src/game/fn_8021929C.cpp": {
        "fn_8021929C": 21,
        "fn_802192F0": 21,
    },
    "src/game/sdk_mtx.cpp": {
        "fn_8002FE50": 8,
        "fn_8002FE7C": 13,
        "fn_8002FEB0": 51,
        "fn_8002FF7C": 50,
        "fn_80030044": 10,
        "fn_80030078": 8,
    },
    "src/game/sdk_os.cpp": {
        "fn_800309C8": 9,
        "fn_800309EC": 1,
        "fn_80030A20": 39,
        "fn_80030ABC": 22,
    },
    "src/game/sdk_os_alarm.cpp": {
        "fn_80030B14": 2,
        "fn_800311BC": 20,
    },
    "src/game/sdk_os_cache.cpp": {
        "fn_800317D0": 5,
        "fn_800317E4": 12,
        "fn_80031814": 13,
        "fn_80031848": 13,
        "fn_8003187C": 12,
        "fn_800318AC": 12,
        "fn_800318DC": 14,
        "fn_80031914": 4,
        "fn_80031924": 5,
        "fn_80031938": 51,
        "fn_80031A3C": 10,
        "fn_80031A64": 9,
        "fn_80031B34": 6,
    },
    "src/game/sdk_os_context.cpp": {
        "fn_80031E38": 73,
        "fn_80031F5C": 74,
        "fn_80032084": 2,
        "fn_8003208C": 2,
        "fn_80032094": 23,
        "fn_800320FC": 32,
        "fn_8003217C": 54,
        "fn_80032254": 2,
        "fn_80032528": 33,
    },
    "src/game/sdk_os_interrupt.cpp": {
        "fn_80032A14": 5,
        "fn_80032A28": 5,
        "fn_80032A3C": 9,
        "fn_80033230": 20,
    },
    "src/game/sdk_os_memory.cpp": {
        "fn_80033340": 32,
        "fn_800333C0": 32,
        "fn_80033440": 6,
    },
    "src/game/sdk_os_reboot.cpp": {
        "fn_80035694": 4,
    },
    "src/game/sdk_os_reset.cpp": {
        "thunk_FUN_80033600": 28,
    },
    "src/game/sdk_os_sync.cpp": {
        "fn_8003468C": 8,
    },
    "src/game/sdk_os_time.cpp": {
        "x_GetTimerTicks__Fv": 6,
        "fn_80035524": 2,
    },
    "src/game/sdk_ppc.cpp": {
        "fn_8001A260": 2,
        "fn_8001A268": 2,
        "fn_8001A270": 2,
        "fn_8001A278": 2,
        "fn_8001A280": 2,
        "fn_8001A288": 2,
        "fn_8001A290": 2,
        "fn_8001A298": 2,
        "fn_8001A2A0": 5,
        "Clear__17CRealTimeProfilerFv": 2,
        "PPCMthid2": 2,
        "fn_8001A2C4": 3,
        "PPCMtwpar": 2,
        "fn_8001A300": 2,
    },
    # SN Systems debugger stub, one hand-written assembly file, approved on 2026-12-22
    # SN library code that is one assembly file in the original, approved on 2026-12-22
    "src/game/sn_runtime_helpers.cpp": {
        "__cvt_fp2unsigned": 18,
        "__shr2u": 1,
        "thunk_FUN_8003e414": 1,
        "thunk_FUN_8003e394": 1,
        "fn_800048F4": 1,
        "thunk_FUN_8003e3d4": 1,
        "fn_800048FC": 1,
        "fn_80004900": 1,
    },
    "src/game/sn_debugger_stub.cpp": {
        "fn_80003380": 63,
        "fn_8000347C": 21,
        "fn_800034D0": 5,
        "fn_800034E4": 29,
        "fn_80003558": 11,
        "fn_80003584": 1,
        "fn_8000358C": 1,
        "fn_80003594": 1,
        "fn_8000359C": 1,
        "fn_800035A4": 1,
        "fn_800035AC": 1,
        "fn_800035B4": 1,
        "fn_800035C0": 22,
        "fn_80003618": 33,
        "fn_8000369C": 20,
        "fn_800036EC": 82,
        "fn_80003834": 49,
        "fn_800038F8": 6,
        "fn_80003914": 17,
        "fn_80003958": 17,
        "fn_8000399C": 21,
        "fn_800039F0": 38,
        "fn_80003A88": 52,
        "fn_80003B58": 16,
        "fn_80003B98": 41,
        "fn_80003C3C": 1,
        "fn_80003C40": 75,
        "fn_80003D6C": 4,
        "fn_80003D7C": 52,
        "lbl_80003E4C": 13,
        "fn_80003E80": 17,
        "fn_80003EC4": 113,
        "fn_80004088": 113,
        "fn_8000424C": 133,
        "fn_80004460": 75,
        "fn_8000458C": 72,
        "fn_800046AC": 39,
        "fn_80004748": 11,
        "fn_80004774": 47,
    },
    "src/game/sdk_thp_dec.cpp": {
        "fn_8021A420": 10,
        "fn_802208B8": 12,
        "InverseDCTTopLuma": 253,
        "InverseDCTTopChroma": 253,
        "InverseDCTBottom": 254,
        "fn_8021F4EC": 415,
        "fn_8021FB68": 426,
        "fn_80220210": 426,
    },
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


CW_FUNCTION = re.compile(r"([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{")
CW_NOT_FUNCTION = {"if", "while", "for", "switch", "catch"}
CW_DIRECTIVE = re.compile(r"(?:nofralloc|fralloc|entry)\b")


def count_cw_asm(src: str) -> list:
    """(line, instruction, function) for all asm in a CodeWarrior source, ignoring comments and strings.

    An `asm` that is not a function or a block gives an entry without a function, which no
    exception can cover.
    """
    src = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), src, flags=re.S)
    src = LITERAL.sub('""', re.sub(r"//[^\n]*", "", src))
    hits = []
    for m in CW_ASM.finditer(src):
        line = src.count("\n", 0, m.start()) + 1
        block = re.match(r"(?:\s*volatile)?\s*\{", src[m.end():])
        if block:
            start = m.end() + block.end()
            names = [f.group(1) for f in CW_FUNCTION.finditer(src, 0, m.start()) if f.group(1) not in CW_NOT_FUNCTION]
            function = names[-1] if names else None
        else:
            head = re.match(r"[^;{}()]*?([A-Za-z_]\w*)\s*\([^;{}]*\)\s*([;{])", src[m.end():])
            if not head:
                hits.append((line, "asm", None))
                continue
            if head.group(2) == ";":
                continue  # A declaration emits nothing
            function = head.group(1)
            start = m.end() + head.end()
        end = src.find("}", start)
        body = src[start:end if end >= 0 else len(src)]
        offset = start
        for row in body.split("\n"):
            for part in row.split(";"):
                part = re.sub(r"^\s*(?:[A-Za-z_]\w*:\s*)*", "", part).strip()
                if part and not CW_DIRECTIVE.match(part):
                    hits.append((src.count("\n", 0, offset) + 1, part, function))
            offset += len(row) + 1
    return hits


def report(src_rel, hits):
    """Print the asm that no recorded exception covers and return its instruction count."""
    hits, excepted = split_exceptions(src_rel, hits)
    note = f" ({excepted} more allowed by docs/asm-exceptions.md)" if excepted else ""
    print(f"{src_rel} {len(hits)} asm instructions{note}")
    for line_num, h, function in hits:
        print(f"    line {line_num:5d}: {h}  [{function}]")
    return len(hits)


def check(src_rel: str) -> int:
    cmd = compile_cmd(src_rel)
    src_file = ROOT / src_rel
    if not src_file.exists():
        print(f"{src_rel} NOT-FOUND")
        return 1

    if "mwcceppc.exe" in cmd:
        return report(src_rel, count_cw_asm(src_file.read_text(errors="replace")))

    tmp_src = src_file.with_name(".asmcheck_" + src_file.name)
    tmp_src.write_text(mark_source(src_file.read_text(errors="replace")))
    try:
        with tempfile.TemporaryDirectory(prefix="asmcheck_") as tmp:
            s_file = Path(tmp) / "out.s"
            # Replace source and -c -o <obj> with -S -o <s_file>
            mod_cmd = cmd.replace(src_rel, str(tmp_src.relative_to(ROOT)))
            if "tools/ngccc.py" in cmd:
                # The SN library compiler: ngccc.py has no -S, it saves the assembly next to the object.
                mod_cmd = re.sub(r"--depfile\s+\S+", f"--save-asm {s_file}", mod_cmd)
                mod_cmd = re.sub(r"-c\s+-o\s+\S+", f"-c -o {Path(tmp) / 'out.o'}", mod_cmd)
            else:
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
            label = LABEL.fullmatch(part)
            if label:
                function = label.group(1)  # A function written as file-scope asm
                continue
            if not part or (part.startswith(".") and not DATA_IN_CODE.match(part)) or part.startswith("#") or re.fullmatch(r"[\w.$]+:", part):
                continue
            hits.append((int(line_num), part, function))

    if src_rel in ASM_BODIED:
        print(f"{src_rel} {len(hits)} asm-bodied")
        return len(hits)

    return report(src_rel, hits)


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
