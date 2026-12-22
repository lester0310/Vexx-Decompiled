#!/usr/bin/env python3
"""Build the compiler that SN Systems used for its own libraries (libm, libgcc).

    python3 tools/sn_library_cc/build.py OUTPUT_DIR

Copies SN's published GCC source from `GC source code/` (never changed in place), applies patches/ and
builds `cc1`. Only the SN library units use it: see "Library compiler" in AGENTS.md.
"""

import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
TEXT = {".c", ".h", ".md", ".def", ".y", ".in"}
GENERATED = ("insn-config.h", "insn-attr.h", "insn-codes.h", "insn-flags.h")


def source_dir() -> Path:
    given = os.environ.get("SN_GCC_SRC")
    return Path(given) if given else ROOT / "GC source code" / "NGC_GNU_SRC" / "NGC"


def prepare(drop: Path, src: Path) -> None:
    for name in ("gcc", "include"):
        shutil.copytree(drop / name, src / name, ignore=shutil.ignore_patterns("ch", "*.scc"))
    for path in src.rglob("*"):
        if path.is_file() and path.suffix in TEXT:
            path.chmod(0o644)
            # The machine description reader rejects carriage returns.
            path.write_bytes(path.read_bytes().replace(b"\r\n", b"\n"))
    for header in (HERE / "host").glob("*.h"):
        shutil.copy(header, src / "gcc" / header.name)
    for patch in sorted((HERE / "patches").glob("*.patch")):
        with open(patch, "rb") as f:
            subprocess.run(["patch", "-p1", "-s", "-d", str(src)], stdin=f, check=True)


def make(work: Path, *args: str) -> None:
    result = subprocess.run(["make", *args], cwd=work, capture_output=True, text=True)
    if result.returncode:
        sys.exit("sn_library_cc: build failed\n" + (result.stdout + result.stderr)[-3000:])


def main() -> int:
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    out = Path(sys.argv[1]).resolve()
    drop = source_dir()
    if not (drop / "gcc" / "config" / "rs6000" / "rs6000.md").exists():
        sys.exit(
            f"sn_library_cc: SN's GCC source is not in {drop}.\n"
            "Extract NGC_GNU_SRC.zip there, or set SN_GCC_SRC to its NGC folder."
        )
    with tempfile.TemporaryDirectory(prefix="sn_library_cc.") as tmp:
        work = Path(tmp)
        prepare(drop, work / "src")
        shutil.copy(HERE / "Makefile", work / "Makefile")
        # Generated headers first: a parallel build can read them half written.
        make(work, *(f"obj/{name}" for name in GENERATED))
        make(work, f"-j{os.cpu_count() or 4}", "all")
        out.mkdir(parents=True, exist_ok=True)
        shutil.copy(work / "cc1", out / "cc1.new")
        os.replace(out / "cc1.new", out / "cc1")
    return 0


if __name__ == "__main__":
    sys.exit(main())
