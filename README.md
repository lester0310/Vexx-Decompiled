Vexx
[![Discord Badge]][discord]
=============
<!-- enable these as they become relevant/usable
[![Build Status]][actions] [![Code Progress]][progress] [![Data Progress]][progress] 
-->
<!--
Move to full when ready.
[Build Status]: https://github.com/AlexWestgarth/Vexx-Decomp/workflows/build.yml/badge.svg
[actions]: https://github.com/AlexWestgarth/Vexx-Decomp/workflows/build.yml
-->

<!--
decomp.dev progress badges. enable when available
See https://decomp.dev/api for an API overview.
[Code Progress]: https://decomp.dev/zeldaret/tww.svg?mode=shield&measure=code&label=Code
[Data Progress]: https://decomp.dev/zeldaret/tww.svg?mode=shield&measure=data&label=Data
[progress]: https://decomp.dev/zeldaret/tww
-->

<!--
Replace with your Discord server's ID and invite URL.
-->
[Discord Badge]: https://img.shields.io/discord/727908905392275526?color=%237289DA&logo=discord&logoColor=%23FFFFFF
[discord]: https://discord.gg/hKx3FJJgrV

A work-in-progress decompilation of Vexx.

An existing copy of the game is required for the retail build. The repository
contains retained disassembly evidence and legacy assembly-backed source; these
are tracked separately from the project's pure C++ recovery objective.

Supported versions:

- `GJXP51` (EU)

Project Methodology: Two-Phase Decompilation Strategy
=====================================================

To maximize research velocity and structural comprehension of the Acclaim Studios Austin *Quagmire* engine while guaranteeing 100% build integrity:

1. **Phase 1: Split topology and C++ recovery.** The retail text has been
   divided into configured units with fallback slices. Many source units still
   contain placeholders or partial bodies; split coverage and successful
   compilation do not establish recovered behavior.
2. **Phase 2: Function recovery and 1:1 byte matching (active).** Recover
   missing behavior, compare target-compiler output with retail, and promote
   a unit to `Object(Matching, ...)` only after verifying the complete unit.
   `NonMatching` units continue to use retail slices in the normal link.

Use SN Systems ProDG 3.9.3 (GCC 2.95.3, C++98) and pure C++ for new or edited
game code. Existing inline assembly and assembly-bodied units remain legacy
work to replace and verify; a clean retail DOL alone does not establish that
the source satisfies this rule. The target DOL SHA-1 is
`8b48e23a123a4a5509f5ee924bda11bfc780b76e`.

`ninja all_source` compiles the configured sources. `ninja build/GJXP51/main.dol`
builds the retail-fallback DOL; verify it with `sha1sum -c config/GJXP51/build.sha1`.
Use `python3 tools/asmcheck.py --all --with-asm-bodied` to audit machine
instructions contributed by assembly; register pins, symbol aliases and empty
assembly constraints require a separate source audit. The dashboard's ObjDiff
metrics are not a substitute for linked-byte verification.


Dependencies
============

Windows
--------

On Windows, it's **highly recommended** to use native tooling. WSL or msys2 are **not** required.  
When running under WSL, [objdiff](#diffing) is unable to get filesystem notifications for automatic rebuilds.

- Install [Python](https://www.python.org/downloads/) and add it to `%PATH%`.
  - Also available from the [Windows Store](https://apps.microsoft.com/store/detail/python-311/9NRWMJP3717K).
- Download [ninja](https://github.com/ninja-build/ninja/releases) and add it to `%PATH%`.
  - Quick install via pip: `pip install ninja`

macOS
------

- Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages):

  ```sh
  brew install ninja
  ```

[wibo](https://github.com/decompals/wibo), a minimal 32-bit Windows binary wrapper, will be automatically downloaded and used.

Linux
------

- Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages).

[wibo](https://github.com/decompals/wibo), a minimal 32-bit Windows binary wrapper, will be automatically downloaded and used.

Building
========

- Clone this repository and enter its directory.

- Copy your game's disc image to `orig/GJXP51`.
  - Supported formats: ISO (GCM), RVZ, WIA, WBFS, CISO, NFS, GCZ, TGC
  - After the initial build, the disc image can be deleted to save space.

- Configure:

  ```sh
  python configure.py
  ```

  To use a version other than `GJXP51` (Europe), specify it with `--version`.

- Build:

  ```sh
  ninja
  ```

Notice
=======

The project uses a pre-release PS2 symbol map as a research aid. Validate names
and behavior against the GameCube binary. Historical handoffs and superseded
scratch files are preserved under `archived/`.

Use `python3 tools/map_ps2_gc_symbols.py --output analysis-notes/ps2-gc-review.tsv` for a
review-only cross-reference; it does not modify `symbols.txt`. The
[local matching guide](docs/decomp_permuter_guide.md) explains how to prepare
retail-target permuter sessions without adding inline assembly.


Diffing
=======

Once the initial build succeeds, an `objdiff.json` should exist in the project root.

Download the latest release from [encounter/objdiff](https://github.com/encounter/objdiff). Under project settings, set `Project directory`. The configuration should be loaded automatically.

Select an object from the left sidebar to begin diffing. Changes to the project will rebuild automatically: changes to source files, headers, `configure.py`, `splits.txt` or `symbols.txt`.

![](assets/objdiff.png)
