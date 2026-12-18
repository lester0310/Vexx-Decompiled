#!/usr/bin/env python3
"""
Vexx Decompilation Permuter Automation Tool.

Prepares and executes decomp-permuter sessions for simple C-compatible sources.
For C++ classes, headers, linkage blocks, or casts, create a reviewed isolated
harness instead; pycparser cannot safely translate arbitrary C++.

Usage:
    python3 tools/search/permute.py game/x_string_reserve [permuter options]
    python3 tools/search/permute.py src/game/x_string_reserve.cpp --stop-on-zero -j4
"""

import os
import re
import sys
import shutil
import subprocess
from pathlib import Path
from elftools.elf.elffile import ELFFile

REPO_ROOT = Path(__file__).resolve().parents[2]
PERMUTER_DIR = REPO_ROOT / "tools" / "decomp-permuter"
NONMATCHINGS_DIR = PERMUTER_DIR / "nonmatchings"


def sanitize_cpp_for_pycparser(content: str) -> str:
    """Preserve C linkage for simple sources and reject unsafe conversion."""
    unsupported = [
        (r'^\s*#\s*include\b', "includes"),
        (r'extern\s+"C"\s*\{', "extern C block"),
        (r'\b(?:static_cast|reinterpret_cast|const_cast|dynamic_cast)\s*<', "C++ cast"),
        (r'\b(?:class|template|namespace)\b', "C++ declaration"),
        (r'\b(?:__asm__|asm)\s*(?:volatile\s*)?\(', "assembly syntax"),
    ]
    for pattern, description in unsupported:
        if re.search(pattern, content, re.MULTILINE):
            raise ValueError(f"{description} requires a manually reviewed, pure-C++ compatible harness")
    return re.sub(r'extern\s+"C"', 'PERM_IGNORE(extern "C")', content)


def prepare_unit(unit_arg: str) -> Path:
    unit_clean = unit_arg.replace("\\", "/").strip()
    if unit_clean.startswith("src/"):
        unit_clean = unit_clean[4:]
    if unit_clean.endswith(".cpp") or unit_clean.endswith(".c"):
        unit_clean = unit_clean.rsplit(".", 1)[0]

    src_cpp = REPO_ROOT / "src" / f"{unit_clean}.cpp"
    if not src_cpp.exists():
        src_cpp = REPO_ROOT / "src" / f"{unit_clean}.c"
        if not src_cpp.exists():
            print(f"Error: Source file not found: src/{unit_clean}.cpp", file=sys.stderr)
            sys.exit(1)

    target_obj = REPO_ROOT / "build" / "GJXP51" / "obj" / f"{unit_clean}.o"
    if not target_obj.exists():
        print(f"Error: Retail target object not found: {target_obj}", file=sys.stderr)
        print("Build the target slice first; a compiled source object is not a retail target.", file=sys.stderr)
        sys.exit(1)

    # The permuter scores the target object's entire .text, not one selected
    # symbol. Multi-function suites need a separately isolated retail target.
    with target_obj.open("rb") as stream:
        elf = ELFFile(stream)
        text_section = elf.get_section_by_name(".text")
        symbols = elf.get_section_by_name(".symtab")
        functions = [symbol for symbol in symbols.iter_symbols()
                     if symbol["st_info"]["type"] == "STT_FUNC"
                     and isinstance(symbol["st_shndx"], int)
                     and elf.get_section(symbol["st_shndx"]) == text_section
                     and symbol["st_size"]]
        if (text_section is None or len(functions) != 1
                or functions[0]["st_value"] != 0
                or functions[0]["st_size"] != text_section["sh_size"]):
            print("Error: Retail target is not a single complete .text function; isolate a function and its relocations first.", file=sys.stderr)
            sys.exit(1)

    unit_name = Path(unit_clean).name
    unit_work_dir = NONMATCHINGS_DIR / unit_name
    if unit_work_dir.exists():
        print(f"Error: Session already exists: {unit_work_dir}; preserve it and use a separate session.", file=sys.stderr)
        sys.exit(1)
    raw_src = src_cpp.read_text(encoding="utf-8")
    try:
        c_src = sanitize_cpp_for_pycparser(raw_src)
    except ValueError as error:
        print(f"Error: {error}", file=sys.stderr)
        sys.exit(1)
    unit_work_dir.mkdir(parents=True)

    # Copy target.o
    dest_target = unit_work_dir / "target.o"
    shutil.copyfile(target_obj, dest_target)

    # Prepare base.c
    dest_base = unit_work_dir / "base.c"
    dest_base.write_text(c_src, encoding="utf-8")

    # Settings are read from the session, not inherited from the parent folder.
    shutil.copyfile(PERMUTER_DIR / "settings.toml", unit_work_dir / "settings.toml")

    # Link/copy compile.sh and settings.toml
    compile_sh = PERMUTER_DIR / "compile.sh"
    dest_compile = unit_work_dir / "compile.sh"
    if not dest_compile.exists():
        try:
            dest_compile.symlink_to(compile_sh)
        except OSError as error:
            print(f"Error: Could not link the compiler wrapper: {error}", file=sys.stderr)
            sys.exit(1)

    return unit_work_dir


def main():
    if len(sys.argv) < 2 or sys.argv[1] in ("-h", "--help"):
        print(__doc__)
        sys.exit(0)

    # Ensure build/binutils is in PATH for objdump
    binutils_dir = str(REPO_ROOT / "build" / "binutils")
    os.environ["PATH"] = f"{binutils_dir}:{os.environ.get('PATH', '')}"

    unit_arg = sys.argv[1]
    extra_args = sys.argv[2:]

    work_dir = prepare_unit(unit_arg)
    print(f"Prepared permutation workdir: {work_dir}")

    # Launch permuter.py
    cmd = [
        sys.executable,
        str(PERMUTER_DIR / "permuter.py"),
        str(work_dir)
    ] + extra_args

    try:
        # The permuter's debug mode writes files in its current directory.
        subprocess.run(cmd, cwd=str(work_dir), check=True)
    except KeyboardInterrupt:
        print("\nPermuter run aborted by user.")
    except subprocess.CalledProcessError as e:
        sys.exit(e.returncode)


if __name__ == "__main__":
    main()
