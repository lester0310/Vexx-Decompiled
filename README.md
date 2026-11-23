# Vexx (GameCube) — Byte-for-Byte Decompilation (WIP)

[![Build Status](https://github.com/lester0310/vexx-decomp/workflows/build.yml/badge.svg)](https://github.com/lester0310/vexx-decomp/actions)
[![License](https://img.shields.io/badge/license-MIT%20%2F%20Academic-blue.svg)](LICENSE)

An ongoing, **AI-assisted, 100% byte-for-byte matching** decompilation of **Vexx** for the Nintendo GameCube (European release, `GJXP51`).

The goal of this project is to recover pure, clean, readable ISO C++98 source code that matches the retail binary identically when compiled with the original compiler toolchain, allowing researchers, modders, and preservationists to study the Acclaim Studios Austin *Quagmire* engine in full detail.

> **Acknowledgments:**  
> This project builds upon the foundational groundwork laid by [Alex Westgarth's vexx-decomp](https://github.com/alexwestgarth/vexx-decomp). We express sincere appreciation and thanks to Alex Westgarth and contributors for the initial split topologies and symbols research. This repository represents an advanced, active continuation with thousands of verified functions, custom local agent validation frameworks, and automated regression tracking.

---

## Current Status (WIP)

- **Target Version:** GameCube PAL / EU (`GJXP51`)
- **DOL SHA-1:** `8b48e23a123a4a5509f5ee924bda11bfc780b76e`
- **Compiler:** SN Systems ProDG 3.9.3 (GCC 2.95.3, C++98, `-O2 -G0`)
- **Completion Milestone:**
  - **1,404+ Complete Units** fully matched and verified
  - **1,980+ Functions** matched with 100% byte equivalence
  - Relocation-normalized and section-aware byte verification gate active

---

## Project Methodology

### 1. Pure C++98 Invariant
- **Zero inline assembly** or register-pin hacks (`register ... asm("rN")`) are allowed in promoted game source.
- Every function is reconstructed as clean, idiomatic C++98 adhering to original compiler behaviors, ABI layouts, and Haifa instruction scheduler rules.

### 2. Four-Gate Verification
A unit is promoted to `Object(Matching, ...)` only after passing four rigorous automated verification gates:
1. `python3 tools/verify_unit.py <unit> --all` &rarr; Relocation-aware exact instruction match (`N/N`).
2. `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` &rarr; Validates bit-perfect whole-binary DOL build (`8b48e23a...`).
3. `python3 tools/asmcheck.py <unit>` &rarr; Confirms zero machine instructions contributed by inline assembly.
4. `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py` &rarr; Regression-checked and logged in progress metrics.

### 3. AI-Assisted Engineering
This project leverages local LLM agents and heuristic compiler-probers (integrated under `tools/agent/` and `tools/probe_shapes.py`) to systematically analyze scheduling quirks, Haifa store LIFO rotations, and register allocator priority heuristics in GCC 2.95.3.

---

## Getting Started

### Prerequisites

#### Linux
Install ninja, Python 3.8+, and standard build utilities:
```bash
sudo apt-get install ninja-build python3 python3-pip
```
The minimal 32-bit Windows execution wrapper [wibo](https://github.com/decompals/wibo) is automatically downloaded and managed during configure.

#### macOS
```bash
brew install ninja python
```

#### Windows
Native PowerShell/CMD tooling is recommended:
- Install [Python 3](https://www.python.org/downloads/)
- Install [ninja](https://github.com/ninja-build/ninja/releases) (`pip install ninja`)

---

## Building

1. **Clone the repository:**
   ```bash
   git clone https://github.com/lester0310/vexx-decomp.git
   cd vexx-decomp
   ```

2. **Provide your original game disc:**
   Place an authentic PAL/EU retail copy in `orig/GJXP51/`:
   ```bash
   # Supported image formats: ISO (GCM), RVZ, WIA, WBFS, CISO, NFS, GCZ, TGC
   cp /path/to/vexx_eu.iso orig/GJXP51/
   ```

3. **Configure the build:**
   ```bash
   python3 configure.py
   ```

4. **Build the retail DOL:**
   ```bash
   ninja
   ```

5. **Verify bit-perfect matching:**
   ```bash
   sha1sum -c config/GJXP51/build.sha1
   # Expected output:
   # build/GJXP51/main.dol: OK
   ```

---

## Interactive Diffing & Inspection

To inspect assembly diffs side-by-side:
- **Objdiff Web/Desktop:** Run [encounter/objdiff](https://github.com/encounter/objdiff) and open this repository directory.
- **Fast CLI diffs:**
  ```bash
  # Unified diff against target
  python3 tools/objdiff_uni.py <unit_name>

  # Relocation-normalized side-by-side diff
  python3 tools/objdiff_side.py build/GJXP51/obj/game/<unit>.o <candidate>.o
  ```

---

## Contributing & Development Rules

Before modifying source files, review:
- [`AGENTS.md`](AGENTS.md): Coding invariants, promotion rules, and avoiding regression during configuration updates.
- [`analysis-notes/evidence/compiler-lever-playbook.md`](analysis-notes/evidence/compiler-lever-playbook.md): Symptom-to-lever guide for ProDG GCC 2.95.3 compiler patterns (store ordering, diamond collapse, FPR allocation).

---

## License

This project is licensed under the terms described in the [`LICENSE`](LICENSE) file. This repository contains only original, clean-room decompiled source code and tooling; no proprietary game discs or assets are redistributed.
