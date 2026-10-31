#!/usr/bin/env python3
"""One-shot side-by-side terminal diff of a function: target (left) vs compiled object (right).

usage: fdiff.py <unit> [symbol] [-n LINES] [--all]
       e.g. tools/fdiff.py game/x_string_reserve reserve__Q25x_std6stringFUi
       e.g. tools/fdiff.py game/x_string_resize

Rebuilds the unit's object first. Prints differing lines unless --all is given.
Uses dtk elf disasm to disassemble both target and compiled ELF objects.
"""
import argparse
import difflib
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VER = os.environ.get("VEXX_VERSION", "GJXP51")
DTK = ROOT / "build" / "tools" / "dtk"

COLOR_RED = "\033[91m"
COLOR_GREEN = "\033[92m"
COLOR_YELLOW = "\033[93m"
COLOR_RESET = "\033[0m"


def parse_disasm(s_path: Path):
    """Parses a dtk disassembly file into a dict of {fn_name: [(offset, insn, raw_line)]}"""
    if not s_path.exists():
        return {}
    content = s_path.read_text(errors="replace")
    functions = {}
    current_fn = None
    fn_insns = []

    # Namespaced C++ symbols are emitted by dtk with `::`; retain the entire
    # qualified name so target and compiled functions can be paired correctly.
    fn_regex = re.compile(r"^\.fn\s+([A-Za-z0-9_:.$]+)")
    insn_regex = re.compile(r"^\s*/\*\s*([0-9A-Fa-f]+)\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f ]+)\s*\*/\s*(.*)$")

    for line in content.splitlines():
        fn_match = fn_regex.match(line)
        if fn_match:
            if current_fn:
                functions[current_fn] = fn_insns
            current_fn = fn_match.group(1)
            fn_insns = []
            continue

        if current_fn:
            if line.startswith(".endfn") or (line.startswith(".") and not line.startswith(".L_") and not line.startswith("/*")):
                if line.startswith(".endfn"):
                    functions[current_fn] = fn_insns
                    current_fn = None
                    fn_insns = []
                continue

            insn_match = insn_regex.match(line)
            if insn_match:
                offset_str = insn_match.group(1)
                opcode_bytes = insn_match.group(2).strip()
                insn_text = insn_match.group(3).strip()
                fn_insns.append((int(offset_str, 16), opcode_bytes, insn_text))

    if current_fn and fn_insns:
        functions[current_fn] = fn_insns
    return functions


def normalize_for_diff(insn_text: str) -> str:
    # Normalize branch target symbol/label (local branches: b, beq, bne, etc., but not bl function calls)
    norm = re.sub(r"^(b(?!l\b)[a-z]*(\.|\+|-)?\s+)\S+", r"\g<1><LABEL>", insn_text)
    # Normalize local branch labels like .L_00000078 or .text+0x198
    norm = re.sub(r"\.L_[0-9A-Fa-f]+", "<LABEL>", norm)
    norm = re.sub(r"\.text\+0x[0-9A-Fa-f]+", "<LABEL>", norm)
    return norm


def main():
    parser = argparse.ArgumentParser(description="Side-by-side terminal diff of target vs compiled function.")
    parser.add_argument("unit", help="Unit name e.g. game/x_string_reserve or src/game/x_string_reserve.cpp")
    parser.add_argument("symbol", nargs="?", default=None, help="Mangled symbol name (optional, diffs first or only fn if omitted)")
    parser.add_argument("--compiled-symbol", default=None, help="Compiled-object symbol when it differs from the target symbol")
    parser.add_argument("-n", "--lines", type=int, default=80, help="Max diff lines to show (default 80)")
    parser.add_argument("--all", action="store_true", help="Show all instructions, not only differing ones")
    parser.add_argument("--no-color", action="store_true", help="Disable colored output")
    args = parser.parse_args()

    # Clean unit name
    unit = args.unit
    if unit.startswith("src/"):
        unit = unit[4:]
    unit = re.sub(r"\.(cpp|c|s)$", "", unit)

    target_obj = ROOT / "build" / VER / "obj" / f"{unit}.o"
    compiled_obj = ROOT / "build" / VER / "src" / f"{unit}.o"

    if not target_obj.exists():
        sys.exit(f"Target object not found: {target_obj}")

    # Rebuild compiled object
    rel_compiled = compiled_obj.relative_to(ROOT)
    r = subprocess.run(["ninja", str(rel_compiled)], cwd=ROOT, capture_output=True, text=True)
    if r.returncode != 0:
        print(r.stdout[-2000:], file=sys.stderr)
        print(r.stderr[-2000:], file=sys.stderr)
        sys.exit(f"Build failed for {rel_compiled}")

    if not DTK.exists():
        sys.exit(f"dtk binary not found: {DTK}")

    with tempfile.TemporaryDirectory(prefix="fdiff_") as tmp_dir:
        tmp_target_s = Path(tmp_dir) / "target.s"
        tmp_ours_s = Path(tmp_dir) / "ours.s"

        r1 = subprocess.run([str(DTK), "elf", "disasm", str(target_obj), str(tmp_target_s)], capture_output=True, text=True)
        if r1.returncode != 0:
            sys.exit(f"dtk disasm failed on target: {r1.stderr}")

        r2 = subprocess.run([str(DTK), "elf", "disasm", str(compiled_obj), str(tmp_ours_s)], capture_output=True, text=True)
        if r2.returncode != 0:
            sys.exit(f"dtk disasm failed on ours: {r2.stderr}")

        target_fns = parse_disasm(tmp_target_s)
        ours_fns = parse_disasm(tmp_ours_s)

    if not target_fns:
        sys.exit(f"No functions disassembled in target {target_obj}")

    # Determine symbol
    symbol = args.symbol
    if not symbol:
        if len(target_fns) == 1:
            symbol = list(target_fns.keys())[0]
        else:
            common = set(target_fns.keys()) & set(ours_fns.keys())
            if len(common) == 1:
                symbol = list(common)[0]
            else:
                print(f"Available symbols in target ({len(target_fns)}):")
                for fn in sorted(target_fns.keys()):
                    status = "present" if fn in ours_fns else "MISSING"
                    print(f"  {fn} ({status})")
                sys.exit("Please specify a symbol to diff.")

    target_symbol = symbol
    compiled_symbol = args.compiled_symbol or symbol
    if target_symbol not in target_fns:
        sys.exit(f"Symbol '{target_symbol}' not found in target. Available: {list(target_fns.keys())}")
    if compiled_symbol not in ours_fns:
        sys.exit(f"Symbol '{compiled_symbol}' not found in compiled object. Available: {list(ours_fns.keys())}")

    L_insns = target_fns[target_symbol]
    R_insns = ours_fns[compiled_symbol]

    L_bytes = len(L_insns) * 4
    R_bytes = len(R_insns) * 4

    # Calculate exact matches
    exact_matches = 0
    max_len = max(len(L_insns), len(R_insns))
    for i in range(min(len(L_insns), len(R_insns))):
        if L_insns[i][1] == R_insns[i][1]:
            exact_matches += 1

    pct = (exact_matches / max_len * 100.0) if max_len > 0 else 100.0

    use_color = not args.no_color and sys.stdout.isatty()
    header_col = COLOR_YELLOW if use_color else ""
    reset_col = COLOR_RESET if use_color else ""
    red_col = COLOR_RED if use_color else ""
    green_col = COLOR_GREEN if use_color else ""

    label = target_symbol if target_symbol == compiled_symbol else f"{target_symbol} (compiled as {compiled_symbol})"
    print(f"{header_col}Diffing {label} in {unit}:{reset_col}")
    print(f"Target size: {L_bytes} B ({len(L_insns)} insns) | Ours size: {R_bytes} B ({len(R_insns)} insns)")
    print(f"Exact opcode match: {exact_matches}/{max_len} ({pct:.2f}%)\n")

    # Align instructions using SequenceMatcher on normalized text
    L_norm = [normalize_for_diff(x[2]) for x in L_insns]
    R_norm = [normalize_for_diff(x[2]) for x in R_insns]

    matcher = difflib.SequenceMatcher(None, L_norm, R_norm)
    shown = 0

    col_w = 46
    print(f"{'Target (Left)':<{col_w}} | {'Ours (Right)':<{col_w}}")
    print(f"{'-' * col_w}-+-{'-' * col_w}")

    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag == "equal":
            for li, ri in zip(range(i1, i2), range(j1, j2)):
                l_off, l_raw, l_txt = L_insns[li]
                r_off, r_raw, r_txt = R_insns[ri]
                is_exact = (l_raw == r_raw)
                if args.all or not is_exact:
                    l_str = f"{l_off:04x}: {l_txt}"
                    r_str = f"{r_off:04x}: {r_txt}"
                    if not is_exact:
                        marker = f"{red_col}*{reset_col}" if use_color else "*"
                        print(f"{marker} {l_str:<{col_w-2}} | {r_str:<{col_w-2}} (reloc diff)")
                    else:
                        print(f"  {l_str:<{col_w-2}} | {r_str:<{col_w-2}}")
                    shown += 1
                    if shown >= args.lines:
                        print("...")
                        return
        else:
            # Differing slice
            sub_len = max(i2 - i1, j2 - j1)
            for k in range(sub_len):
                li = i1 + k if i1 + k < i2 else None
                ri = j1 + k if j1 + k < j2 else None

                l_str = f"{L_insns[li][0]:04x}: {L_insns[li][2]}" if li is not None else ""
                r_str = f"{R_insns[ri][0]:04x}: {R_insns[ri][2]}" if ri is not None else ""

                marker = f"{red_col}*{reset_col}" if use_color else "*"
                print(f"{marker} {l_str:<{col_w-2}} | {r_str:<{col_w-2}}")
                shown += 1
                if shown >= args.lines:
                    print("...")
                    return

    if shown == 0 and not args.all:
        print(f"{green_col}No differences found! (Instructions match exactly){reset_col}")


if __name__ == "__main__":
    main()
