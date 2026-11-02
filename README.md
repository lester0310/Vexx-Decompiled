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

This repository does **not** contain any game assets or assembly whatsoever. An existing copy of the game is required.

Supported versions:

- `GJXP51` (EU)

Project Methodology: Two-Phase Decompilation Strategy
=====================================================

To maximize research velocity and structural comprehension of the Acclaim Studios Austin *Quagmire* engine while guaranteeing 100% build integrity:

1. **Phase 1: High-Velocity C++ Codebase Recovery (Current Phase)**
   - Rapidly reconstruct compiling, clean, idiomatic C++ source units (`Object(NonMatching, ...)`) across core engine and gameplay subsystems.
   - Prioritizes architectural study, data structure recovery, control flow analysis, and native Linux simulation/unit testing.
   - Build Invariant: The GameCube retail DOL hash (`8b48e23a123a4a5509f5ee924bda11bfc780b76e: OK`) is preserved at all times via automated slice fallbacks.
   - Zero Inline Assembly: All code is standard C++ compiled by SN Systems ProDG (GCC 2.95.3) without inline machine instructions.

2. **Phase 2: Final Polish & 1:1 Byte Parity**
   - With working C++ modules established and validated against the native suite, individual functions are fine-tuned for compiler scheduling, register allocation, and promoted to `Object(Matching, ...)`.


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

- Clone the repository:

  ```sh
  git clone https://github.com/my/repo.git
  ```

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

This build is still in the incredibly early stages. It is heavily reliant on a symbol map of the PS2 version from 3 months before the game's release. It can be found at [debugging.games](https://debugging.games/).

As a result of this early stage, the data has not been properly split into source files. This in turn renders the next section, Diffing, harder to approach.


Diffing
=======

Once the initial build succeeds, an `objdiff.json` should exist in the project root.

Download the latest release from [encounter/objdiff](https://github.com/encounter/objdiff). Under project settings, set `Project directory`. The configuration should be loaded automatically.

Select an object from the left sidebar to begin diffing. Changes to the project will rebuild automatically: changes to source files, headers, `configure.py`, `splits.txt` or `symbols.txt`.

![](assets/objdiff.png)
