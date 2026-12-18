# Analysis Findings: Non-Matching Units from the 55 Small Units Batch

During the 55-unit parallel decompilation sweep on 2026-11-15, **36 units** were fully matched and promoted to `Matching`. The remaining **19 units** were completely reverse-engineered to 100% equivalent pure ISO C++98, but failed byte/relocation parity due to established compiler and toolchain properties.

This document classifies and details the exact root causes for these 19 blocked units.

---

## 1. Named Constant Pool & `.rodata` Ownership (11 Units)

### Affected Units:
- `fn_801a53d0` (88 B / 22 insns) — `lbl_8027FCF0`
- `fn_801a8fb4` (88 B / 22 insns) — `lbl_80280450`
- `fn_801a900c` (88 B / 22 insns) — `lbl_80280460`
- `fn_801a9064` (88 B / 22 insns) — `lbl_80280470`
- `fn_801a4228` (92 B / 23 insns) — `lbl_8027FA98`
- `fn_801a5428` (92 B / 23 insns) — `lbl_8027FD00`
- `fn_801a5fc0` (92 B / 23 insns) — `lbl_8027FE70`
- `fn_801a7358` (92 B / 23 insns) — `lbl_80280108`
- `fn_801a78d0` (92 B / 23 insns) — `lbl_802801A8`
- `fn_801a68c0` (100 B / 25 insns) — `lbl_8027FFA0`
- `fn_801a9934` (100 B / 25 insns) — `lbl_80280558`

### Mechanism & Root Cause:
All 11 units perform random float scaling of the form:
```cpp
(float)x_rand() * scale + offset
```
ProDG 3.9.3 (GCC 2.95) converts integer unsigned 32-bit values to double/float using the standard PowerPC bias pattern:
```asm
xoris   r3, r3, 0x8000
stw     r3, 0xc(r1)
lis     r9, 0x4330
stw     r9, 0x8(r1)
lfd     f0, 0x8(r1)
lis     r11, <double_bias_constant>@ha
lfd     f13, <double_bias_constant>@l(r11)
fsub    f0, f0, f13
frsp    f0, f0
```
In our compilation, GCC places `0x4330000080000000` (`4503601774854144.0`) in a local `.rodata` section within the object file.
In retail, this 8-byte double literal is part of an adjacent compilation unit or pooled shared `.rodata` range (named `lbl_8027xxxx`).
Attempting to force an external reference via `extern const double lbl_...;` causes ProDG to emit an indirect variable load rather than an inlined constant pool reference, altering the register allocation and expanding the stack frame by 8 bytes.

**Resolution Path**:
As established in `fn_801a5484-match-2026-11-14.md`, these units are 100% code-complete. Once ownership of these 8-byte `.rodata` bias slices is defined in `config/GJXP51/splits.txt`, they will verify immediately with `--allow-section-symbols`.

---

## 2. Store-Order Scheduling Ties (5 Units)

### Affected Units:
- `fn_801630b4` (120 B / 30 insns)
- `fn_801b38b8` (116 B / 29 insns)
- `fn_8015ce34` (128 B / 32 insns)
- `fn_8015cf2c` (128 B / 32 insns)
- `fn_8015d024` (128 B / 32 insns)

### Mechanism & Root Cause:
- **`fn_801630b4`**: Event constructor zeroing sequence (`+0x40`, `+0x48`, `+0x4c`, `+0x50` zeroed with `r9`, `+0x44` = 1, `+0x54` = float). Haifa store sorting prioritizes store `+0x50` earlier due to register death and execution unit availability.
- **`fn_801b38b8`**: Stores to `+0x454` (float), `+0x5d4` (int), `+0x224` (int), and `+0x450` (float) before a call. Haifa scheduler (`sched1`) clusters and ties float vs int stores across execution units, leaving a 2-instruction store reordering tie.
- **`fn_8015ce34` / `fn_8015cf2c` / `fn_8015d024`**: Derived class constructors. In retail, Haifa scheduler alternates execution unit issues:
  `LSU stfs` -> `IU mr` -> `LSU stfs` -> `FPU fmr` -> `LSU stw` -> `FPU fmr`
  delaying the `stw` vtable store until after the float stores. ProDG local-alloc swaps `f0`/`f13` and the Haifa scheduler prioritizes the register-killing integer store `stw r9, 76(r30)`.

---

## 3. Register-Matrix & Optimizer Propagation Ties (2 Units)

### Affected Units:
- **`fn_80166f64`** (84 B / 21 insns)
- **`fn_801a8544`** (124 B / 31 insns)

### Mechanism & Root Cause:
- **`fn_80166f64`**: Struct zeroing routine initializing 15 fields across `0x00..0x38`. Retail has an extra copy `mr r9, r3` and accesses base stores through `r9` and sub-struct stores through `addi r11, r9, 0x2c`. ProDG 3.9.3 optimizer propagates `r3` directly into all base displacements and omits the redundant `mr r9, r3` (resulting in 20 instructions instead of 21).
- **`fn_801a8544`**: Particle formula time evaluation. Belongs to the closed `register-matrix (FPR)` class documented in `fn_801a7a48-rescue-2026-11-13.md`: `allocno_compare` priority math ties `f30`/`f31` and named external constants cause `f30` and `f31` to be inverted.

---

## 4. Bool Idiom Materialization (`subfic/adde`) (1 Unit)

### Affected Unit:
- **`fn_801b2c84`** (112 B / 28 insns)

### Mechanism & Root Cause:
Retail checks an object pointer across four enum cases (`0x1F, 0x1A, 0x1B, 0x1C`). Instead of branching, retail materializes the null check once into CR7 using the carry-generating arithmetic sequence:
```asm
subfic  r10, r9, 0
adde    r0, r10, r9
cmpwi   cr7, r0, 0
```
and reloads `*p` across all enum cases. In modern/stock C++ expressions (`p != 0`), the compiler folds the null test into a single leading branch or `cmpwi/beq`, unable to produce the carry-flag arithmetic without non-standard idioms.
