<p align="center">
  <img src="docs/images/hero.jpg" alt="Vexx reaches forward with the Astani War Talons as Dark Yabu’s glowing eyes loom behind him." width="100%">
</p>

# Vexx Decompiled

*A matching decompilation of **Vexx** for the Nintendo GameCube*

![Status](https://img.shields.io/badge/Status-All%20code%20matches-2ea44f?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-GameCube-6a5acd?style=flat-square)
![Region](https://img.shields.io/badge/Region-GJXP51%20%2F%20EU-2f80ed?style=flat-square)
![CPU](https://img.shields.io/badge/CPU-PowerPC%20Gekko-555?style=flat-square)
![Compiler](https://img.shields.io/badge/Compiler-SN%20ProDG%203.9.3-8a2be2?style=flat-square)
![Language](https://img.shields.io/badge/Language-C%2B%2B98-00599c?style=flat-square&logo=cplusplus&logoColor=white)

![Names](https://img.shields.io/badge/Functions%20with%20a%20name-10715%20%2F%2010715%20(100.0%25)-d29922?style=flat-square)
![DOL](https://img.shields.io/badge/main.dol-SHA--1%20OK-2ea44f?style=flat-square)
![Host](https://img.shields.io/badge/Host-macOS%20(Apple%20Silicon)-000?style=flat-square&logo=apple&logoColor=white)
[![License](https://img.shields.io/badge/License-CC0%201.0-lightgrey?style=flat-square)](LICENSE)

### **[REQUIREMENTS](#requirements) | [BUILDING](#building-and-verifying) | [LAYOUT](#project-layout) | [CONTRIBUTING](#contributing) | [OTHER PROJECTS](#for-other-gamecube-decompilation-projects) | [PORTS](#using-the-code-in-a-port) | [PROGRESS](#progress)**

<a href="#progress"><picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/images/progress/phase-dark.svg">
  <img src="docs/images/progress/phase-light.svg" alt="The finished work: code, data, function names and source files, then the current phase with the names by area of the game" width="100%">
</picture></a>

> [!NOTE]
> This repository contains **no files from the game disc**: no levels, models, sound or fonts,
> only source code, tools and notes. To build it you need your own, legally obtained copy of
> **Vexx** for the Nintendo GameCube, European release (`GJXP51`). The build extracts what it needs
> from that copy on your machine.

**Vexx Decompiled** is a matching decompilation of **Vexx** (Acclaim Studios Austin, 2003) for the
Nintendo GameCube. The goal is to rewrite the game's machine code as clean, readable
**ISO C++98** that, when compiled with the game's original compiler (SN Systems ProDG 3.9.3,
GCC 2.95-based), produces **byte-for-byte the same** `main.dol` as the retail release.

### Current state

**All of the game's code is decompiled.** Every function of the program compiles to exactly the retail code, and `main.dol`
is built from this source:

- **Code:** all functions match, from the game itself to the Nintendo SDK, the C runtime and the start-up code. A few of them contain
  assembly where the original did ([list and evidence](docs/asm-exceptions.md)).
- **Data:** all of the planned data inside the program (text, numbers, tables and class method tables) comes from the source. Fonts,
  and the sound program and tables of Nintendo's libraries, are finished content rather than code. They stay out of this
  repository on purpose, and the build takes them from your own copy of the game.
- **Names:** every function has a name instead of an address. Where a PlayStation 2 build of the game
  proves the original name, that name is used. The others have a descriptive name of our own, clearly marked as such.
- **Source files:** all 330 original source files that we know of are one file here again, under their own names where these are known.
  The place of three functions (`x_qsort`, its helper and `x_memcpy`, now in `x_plus.cpp`) is inferred.

What remains is to make the source better to read: real classes with named fields, better names where ours are guesses, and
fewer of the [places that exist only for the match](#using-the-code-in-a-port). After that comes the goal of the project: source that
developers can use for ports.

This makes the game's engine something you can read, study and document, instead of a
wall of PowerPC instructions. Every function is checked against the retail binary with a
relocation-aware byte comparison, and the whole DOL must still hash to the retail SHA-1
after every change.

The project is AI-assisted: analysis tools, a shape prober and a permuter help explore how
the old compiler schedules instructions and allocates registers, and every finding is
recorded in [`analysis-notes/`](analysis-notes/README.md) so the next attempt starts
from evidence rather than guesswork.

> [!TIP]
> **Acknowledgments.** This project builds on the groundwork of
> [Alex Westgarth's vexx-decomp](https://github.com/alexwestgarth/vexx-decomp), whose split
> layout and symbol research made this continuation possible. Thank you to Alex and everyone
> who contributed there.

---

## Requirements

| What | Notes |
|---|---|
| A retail copy of Vexx (EU, `GJXP51`) | Your own disc image or its extracted `sys/main.dol` |
| Python 3.8+ | `brew install python` on macOS |
| ninja | `brew install ninja` on macOS |
| Rosetta 2 (Apple Silicon) | Runs the x86_64 `wibo` binary that hosts the Windows compiler |
| SN Systems' GCC source | From ProDG 3.9.3's source release: extract `NGC_GNU_SRC.zip` into `GC source code/`, or set `SN_GCC_SRC` to its `NGC` folder. Used to build the compiler of SN's own libraries ([`tools/sn_library_cc`](tools/sn_library_cc/README.md)) |
| `make` and `clang` (macOS) or `gcc` (Linux) | Build that compiler; on macOS, `xcode-select --install` |

Everything else (SN ProDG 3.9.3 compilers, PowerPC binutils, [decomp-toolkit](https://github.com/encounter/decomp-toolkit),
[objdiff](https://github.com/encounter/objdiff) and [wibo](https://github.com/decompals/wibo))
is downloaded automatically into `build/` the first time you run `ninja`.

macOS on Apple Silicon is the primary, tested host. The Windows compiler always runs through
the tracked wrapper [`tools/wibo`](tools/wibo), never through `wine`.

## Building and verifying

1. **Clone the repository**

   ```bash
   git clone https://github.com/lester0310/Vexx-Decompiled.git
   cd Vexx-Decompiled
   ```

2. **Add your game.** Put your EU disc image in `orig/GJXP51/`
   (ISO/GCM, RVZ, WIA, WBFS, CISO, NFS, GCZ or TGC), or the extracted DOL at
   `orig/GJXP51/sys/main.dol`.

3. **Configure and build**

   ```bash
   python3 configure.py
   ninja
   ```

4. **Check the result against retail**

   ```bash
   shasum -a 1 -c config/GJXP51/build.sha1
   ```

   Expected: `build/GJXP51/main.dol: OK`
   (SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`).

5. **Refresh the progress report and dashboard** (optional)

   ```bash
   ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py
   ```

   Open [`analysis-notes/decomp_progress_dashboard.html`](analysis-notes/decomp_progress_dashboard.html)
   in a browser to explore progress unit by unit.

Commands for single units are in the [matching guide](docs/matching-method.md#6-working-on-a-unit).

## Project layout

A *unit* is a source path under `src/` without `.cpp`, for example `game/Portal`.

| Path | What it holds |
|---|---|
| `src/game/` | Recovered game source, one file per unit (`.cpp`, and `.c` for the C libraries) |
| `config/GJXP51/` | `splits.txt`, `symbols.txt`, `build.sha1` and the dtk config |
| `configure.py` | Build configuration and the promotion set (`Object(Matching, ...)`) |
| `build/GJXP51/obj/` | Retail target objects, split from your DOL |
| `build/GJXP51/src/` | Objects compiled from this repo's source |
| `build/GJXP51/asm/` | Retail disassembly |
| `tools/` | Build chain and gates (`verify_unit.py`, `asmcheck.py`, `generate_dashboard.py`, `gen_pending_units.py`, `wibo`) |
| `tools/names/` | Names of functions (`names.tsv`) and data (`data_names.tsv`) with their evidence, and the tools that check and apply them |
| `tools/diff/`, `tools/search/` | Diff/dump tools, shape prober and near-match kit |
| `analysis-notes/` | Progress dashboard, naming plan, per-unit history and the compiler lever playbook |
| `docs/` | Matching guide, SN GCC guide, approved assembly, permuter guide, reference projects |
| `PENDING-UNITS.md` | Units that do not match. The list is empty; it shows at once when a change breaks one |
| `tests/` | Tool tests: `python3 -m unittest discover -s tests` |

## Contributing

Read [`AGENTS.md`](AGENTS.md) first: it has the rules, the paths and the full workflow.

### Better names

Every function has a name, but about 2,000 of them are our own. Help is most useful with those, and with the data: most data
objects are still called by their address, for example `lbl_802677AC`.

1. **Pick a function** and read what it does in `src/game/`. Our own names have the comment
   `// Name INFERRED (not recovered): ...`. List the data without a name with
   `grep '^lbl_' config/GJXP51/symbols.txt`.
2. **Find evidence for a name.** A name from the original game always comes before one of ours.
   A guess is welcome when it describes what the code does.
3. **Add a row** to [`tools/names/names.tsv`](tools/names/names.tsv), or change the one that is there, and say what supports the
   name: `PS2` (the PlayStation 2 build has it and the code agrees), `STRING` (a text in the game
   names it) or `INFERRED` (our own description).
4. **Apply it with the tool**, never by hand: `python3 tools/names/rename.py` shows the changes, and
   `--write` makes them. It also marks inferred names in the source. To replace a name, add its address with the
   reason to [`tools/names/reviewed.tsv`](tools/names/reviewed.tsv) and use `--correct`.

The PlayStation 2 build is not part of this repository. The
[naming plan](analysis-notes/sessions/2026-12-25-naming-phase.md) explains the method and what comes next.

### Better source

All functions match, so a change here must keep the match. These help most:

- **Guesses that exist only for the match.** Some functions match only with a value that nothing reads, or a loop that never runs.
  [`AGENTS.md`](AGENTS.md) lists each one. If you find ordinary C++ that gives the same bytes, it replaces the guess.
- **Classes and fields.** Fields such as `unknown0`, and types that a file still declares for itself.

If you know GCC 2.95, the [matching guide](docs/matching-method.md) and the
[compiler lever playbook](analysis-notes/evidence/compiler-lever-playbook.md) explain how the compiler was persuaded.

### Before you send a change

- **The game must stay identical:** `ninja && shasum -a 1 -c config/GJXP51/build.sha1` shows `OK`.
- **The tests pass:** `python3 -m unittest discover -s tests`.
- **Game source is C++98:** no inline assembly, no register pins, and no changed build flags to force
  a match. The rule stops shortcuts. Assembly that the original game had is correct source, and the
  approved cases are listed in [`AGENTS.md`](AGENTS.md) and [`docs/asm-exceptions.md`](docs/asm-exceptions.md).
- **No original material:** no game data, and no code copied from leaked or unlicensed sources.

## For other GameCube decompilation projects

The [**compiler lever playbook**](analysis-notes/evidence/compiler-lever-playbook.md) may be the most useful file here outside of Vexx. It
lists what we learned about the compiler of this game, GCC 2.95.3 from SN Systems' ProDG 3.9.3, as an index of symptoms: *what the difference
looks like* → *why the compiler does it* → *which change in the source fixes it*. It has more than 200 entries on register allocation,
instruction order, stack size, constants, inline functions and method tables, each with the function where it was measured.

It is for games built with ProDG or a close GCC 2.95. For games built with CodeWarrior, only the general method applies:
the [matching guide](docs/matching-method.md) has the order in which to look at a function that will not match. If the playbook helps you, or you
find a mistake in it, please open an issue.

## Using the code in a port

The source is written to match the GameCube game, so a port has to look out for a few things:

- **Names:** a function under a `// Name INFERRED (not recovered): ...` comment has a name that we
  chose. It describes the code, but the original developers called it something else.
- **Assembly:** a small number of functions use GameCube assembly, as the original did. A port must
  replace them. [`docs/asm-exceptions.md`](docs/asm-exceptions.md) lists each one with its purpose or evidence.
- **Code only for the match:** some units contain a guess for original code that left no trace
  except its effect on the compiler. The comments there say so, [`AGENTS.md`](AGENTS.md) lists them, and a
  port can drop them. Those behind `MATCHING_BUILD` are left out unless you define it.

## Progress

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/images/progress/map-dark.svg">
  <img src="docs/images/progress/map-light.svg" alt="Progress map: functions with a name, and code that matches retail" width="100%">
</picture>

<!-- progress:start (generated by tools/generate_dashboard.py; edits here are overwritten) -->
Figures of the source in `src/game/`, matching the
[progress dashboard](analysis-notes/decomp_progress_dashboard.html), from
`build/GJXP51/report.json` (2026-12-27):

| Measure | Matched | Total | % |
|---|---:|---:|---:|
| Units configured `Matching` | 831 | 831 | 100.0% |
| Functions | 10,716 | 10,716 | 100.0% |
| Code bytes (ObjDiff matched) | 2,440,728 | 2,440,728 | 100.0% |
| Data bytes in the source (whole DOL) | 739,456 | 739,456 | 100.0% |
| `main.dol` SHA-1 | — | — | OK |

Names: 10,715 of 10,715 functions have a name instead of an address (100.0%).

The data total leaves out 88,468 bytes of finished content that stays in your own copy of the game on purpose:
fonts, and the sound program and tables of Nintendo's libraries.

The functions and code bytes are those of the whole `main.dol`, including the SDK, the C runtime and the start-up code.
<!-- progress:end -->

The [progress dashboard](analysis-notes/decomp_progress_dashboard.html) has more detail and a history that you
can play back. Download the repository and open the file in a browser.

## License

Released under [CC0 1.0](LICENSE). This repository contains only decompiled source code
and tooling written for this project; no files from the game disc are
included. *Vexx* is a trademark of its respective owner; this project is not affiliated
with or endorsed by it.

By contributing to this repository, you agree that your contributions are released under
the same CC0 1.0 dedication.

Third-party code bundled here keeps its own license: [`tools/decomp-permuter/`](tools/decomp-permuter/LICENSE)
is MIT-licensed (© Simon Lindholm and contributors). The `libm_*` files in `src/game/` are newlib's fdlibm
(© Sun Microsystems, permissive notice in each file). The `libgcc*` files there and the patches in
[`tools/sn_library_cc/`](tools/sn_library_cc/README.md) are from GCC (GPL 2 or later; the libgcc files also carry GCC's
linking exception). The build tools downloaded into `build/`
(SN ProDG, wibo, decomp-toolkit, objdiff, binutils) are not part of this repository and are
covered by their own licenses.
