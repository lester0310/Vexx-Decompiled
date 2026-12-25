<p align="center">
  <img src="docs/images/hero.jpg" alt="Vexx reaches forward with the Astani War Talons as Dark Yabu’s glowing eyes loom behind him." width="100%">
</p>

# Vexxed

*A matching decompilation of **Vexx** for the Nintendo GameCube*

![Status](https://img.shields.io/badge/Status-WIP-orange?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-GameCube-6a5acd?style=flat-square)
![Region](https://img.shields.io/badge/Region-GJXP51%20%2F%20EU-2f80ed?style=flat-square)
![CPU](https://img.shields.io/badge/CPU-PowerPC%20Gekko-555?style=flat-square)
![Compiler](https://img.shields.io/badge/Compiler-SN%20ProDG%203.9.3-8a2be2?style=flat-square)
![Language](https://img.shields.io/badge/Language-C%2B%2B98-00599c?style=flat-square&logo=cplusplus&logoColor=white)

![Names](https://img.shields.io/badge/Functions%20with%20a%20name-5075%20%2F%2010715%20(47.4%25)-d29922?style=flat-square)
![Units](https://img.shields.io/badge/Game%20units-2453%20%2F%202461%20(99.7%25)-2ea44f?style=flat-square)
![Functions](https://img.shields.io/badge/Game%20functions-10698%20%2F%2010713%20(99.9%25)-3fb950?style=flat-square)
![Code](https://img.shields.io/badge/Game%20code-98.6%25-3fb950?style=flat-square)
![DOL](https://img.shields.io/badge/main.dol-SHA--1%20OK-2ea44f?style=flat-square)
![Host](https://img.shields.io/badge/Host-macOS%20(Apple%20Silicon)-000?style=flat-square&logo=apple&logoColor=white)
[![License](https://img.shields.io/badge/License-CC0%201.0-lightgrey?style=flat-square)](LICENSE)

### **[REQUIREMENTS](#requirements) | [BUILDING](#building-and-verifying) | [LAYOUT](#project-layout) | [CONTRIBUTING](#contributing-matching-a-unit) | [PROGRESS](#progress)**

<a href="#progress"><picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/images/progress/phase-dark.svg">
  <img src="docs/images/progress/phase-light.svg" alt="Current phase: how many functions have their real name, by area of the game" width="100%">
</picture></a>

> [!NOTE]
> This repository contains **no game code, data or assets**. To build it you need your own,
> legally obtained copy of **Vexx** for the Nintendo GameCube, European release (`GJXP51`).
> The build extracts what it needs from that copy on your machine; nothing from the retail
> disc is redistributed here.

**Vexxed** is a matching decompilation of **Vexx** (Acclaim Studios Austin, 2003) for the
Nintendo GameCube. The goal is to rewrite the game's machine code as clean, readable
**ISO C++98** that, when compiled with the game's original compiler (SN Systems ProDG 3.9.3,
GCC 2.95-based), produces **byte-for-byte the same** `main.dol` as the retail release.

That makes the game's engine something you can read, study and document, instead of a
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
   git clone https://github.com/lester0310/Vexxed.git
   cd Vexxed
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

Useful single-object commands:

```bash
# Rebuild one unit and print its exact compile line
ninja build/GJXP51/src/game/<name>.o
ninja -t commands build/GJXP51/src/game/<name>.o | tail -1

# Diff a unit against retail
python3 tools/diff/objdiff_uni.py <unit>
```

You can also open the repository in [objdiff](https://github.com/encounter/objdiff)
(desktop or web) for an interactive side-by-side diff; `objdiff.json` is generated by the build.

## Project layout

A *unit* is a source path under `src/` without `.cpp`, for example `game/fn_801ae710`.

| Path | What it holds |
|---|---|
| `src/game/` | Recovered game source, one `.cpp` per unit |
| `config/GJXP51/` | `splits.txt`, `symbols.txt`, `build.sha1` and the dtk config |
| `configure.py` | Build configuration and the promotion set (`Object(Matching, ...)`) |
| `build/GJXP51/obj/` | Retail target objects, split from your DOL |
| `build/GJXP51/src/` | Objects compiled from this repo's source |
| `build/GJXP51/asm/` | Retail disassembly |
| `tools/` | Build chain and gates (`verify_unit.py`, `asmcheck.py`, `generate_dashboard.py`, `gen_pending_units.py`, `wibo`) |
| `tools/diff/`, `tools/search/` | Diff/dump tools, shape prober and near-match kit |
| `analysis-notes/` | Per-unit history, the compiler lever playbook and the blocked registry |
| `docs/` | Matching method, SN GCC guide, permuter guide, reference projects |
| `PENDING-UNITS.md` | Work queue, nearest match first |
| `tests/` | Tool tests: `python3 -m unittest discover -s tests` |

## Contributing: matching a unit

Read [`AGENTS.md`](AGENTS.md) first: it has the invariants, the paths and the full workflow.
In short:

1. **Pick a unit** from [`PENDING-UNITS.md`](PENDING-UNITS.md)
   (`grep -m1 -n '^- \[ \]' PENDING-UNITS.md`) and read its history in
   `analysis-notes/units/<unit>/index.md`.
2. **Write pure C++98** in `src/game/<unit>.cpp`. No inline asm, no register pins
   (`register ... asm("rN")`), no empty asm constraints, and no changes to the build flags
   (`-O2 -G0 -lang=c++`) to force a match.
3. **Pass all four gates** before promoting the unit to `Object(Matching, ...)` in `configure.py`:

   | Gate | Command | Must show |
   |---|---|---|
   | Function bytes | `python3 tools/verify_unit.py <unit> --all` | `OK <SYMBOL> N/N` |
   | Whole DOL | `ninja build/GJXP51/main.dol && shasum -a 1 -c config/GJXP51/build.sha1` | `OK` |
   | No asm | `python3 tools/asmcheck.py <unit>` | 0 asm instructions |
   | Report | `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py` | no regressions |

4. **Record what you learned**: a dated bullet with the measured score under `## Attempts`
   in the unit's `index.md`, and any reusable trick in the
   [compiler lever playbook](analysis-notes/evidence/compiler-lever-playbook.md).
5. **Commit a verified promotion immediately**, with the gate results in the message.

Stuck on a near-match? Start with the
[compiler lever playbook](analysis-notes/evidence/compiler-lever-playbook.md), then
[`docs/matching-method.md`](docs/matching-method.md) and
[`docs/sn_gcc_matching_guide.md`](docs/sn_gcc_matching_guide.md).

## Progress

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/images/progress/map-dark.svg">
  <img src="docs/images/progress/map-light.svg" alt="Progress map: functions with a name, and code that matches retail" width="100%">
</picture>

<!-- progress:start (generated by tools/generate_dashboard.py; edits here are overwritten) -->
Game code (`src/game/`) figures, matching the
[progress dashboard](analysis-notes/decomp_progress_dashboard.html), from
`build/GJXP51/report.json` (2026-12-25):

| Measure | Matched | Total | % |
|---|---:|---:|---:|
| Units configured `Matching` | 2,453 | 2,461 | 99.7% |
| Functions | 10,698 | 10,713 | 99.9% |
| Code bytes (ObjDiff matched) | 2,406,876 | 2,440,332 | 98.6% |
| `main.dol` SHA-1 | — | — | OK |

Naming phase: 5,075 of 10,715 functions of the whole DOL have a name instead of an address (47.4%).

These cover the game code only. Counting the whole DOL, including the SDK and runtime
libraries, the report has 2,912 units, 10,717 functions and 2,440,732 code bytes.
<!-- progress:end -->

Many early units are small single-function splits, which is why units run well ahead of
code bytes. The large engine units (player, collision, rendering) are where most of the
remaining work is.

## License

Released under [CC0 1.0](LICENSE). This repository contains only decompiled source code
and tooling written for this project; no proprietary game discs, code or assets are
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
