# Comprehensive Diagnostic & Blocker Summary: Small / Direct Tier (≤ 128 Bytes)
**Date:** 2026-11-15  
**Target Architecture:** PowerPC 750CL (Gekko)  
**Toolchain:** SN Systems ProDG 3.9.3 (GCC 2.95.3 base) `-O2 -G0 -lang=c++`  
**Target Binary:** Vexx (GJXP51, EU)  
**Total Units in Block:** 28 Non-Matching units (100% functionally reconstructed in C++98, blocked on compiler/toolchain invariants)

---

## 1. Executive Summary & Root Cause Breakdown

The 28 blocked small units divide cleanly into **5 fundamental compiler & toolchain mechanics**:

| Blocker Category | Units Count | Primary Root Cause / Mechanism | Feasibility & Resolution Path |
| :--- | :---: | :--- | :--- |
| **A. Named Constant Pool (`.rodata` Ownership)** | **11** | Unsigned-to-float bias (`lbl_8027xxxx` / `lbl_8028xxxx` = `0x4330000080000000`). Retail links shared label; compiler emits local `.rodata`. | **100% Solved**: Blocked only by split ownership in `splits.txt`. Identical to `fn_801a5484`. |
| **B. Store-Order Scheduling Ties (Haifa Sched1)** | **7** | LSU vs IU/FPU execution unit clustering ties in leaf constructors/setters. | **High**: Permuter C-mode / structural reordering (`vec.Set` / assignment chains). |
| **C. Bool Idiom Materialization (`subfic/adde`, `cror`)** | **3** | Retail uses carry-flag arithmetic or condition register boolean materialization (`subfic/adde` into CR7). | **Medium**: Specialized arithmetic or branch-free boolean idioms without inline asm. |
| **D. Addressing & Instruction Count Ties (`addi` base)** | **4** | Concrete struct/vector copy emits direct displacements vs retail `addi` base + indexed offset. | **Medium**: Local reference bindings, casting through intermediate vector types. |
| **E. Register-Matrix & Optimizer Propagation** | **3** | ProDG constant/pointer propagation omits redundant `mr` or flips `f30`/`f31` priority ties. | **Research**: Lifetime extension via shared function-scope pseudos (`REGNO_LAST_UID`). |

---

## 2. Category A: Named Constant Pool & `.rodata` Ownership (11 Units)

### Affected Units:
1. `fn_801a53d0` (88 B / 22 insns) — Relocation: `lbl_8027FCF0`
2. `fn_801a8fb4` (88 B / 22 insns) — Relocation: `lbl_80280450`
3. `fn_801a900c` (88 B / 22 insns) — Relocation: `lbl_80280460`
4. `fn_801a9064` (88 B / 22 insns) — Relocation: `lbl_80280470`
5. `fn_801a4228` (92 B / 23 insns) — Relocation: `lbl_8027FA98`
6. `fn_801a5428` (92 B / 23 insns) — Relocation: `lbl_8027FD00`
7. `fn_801a5fc0` (92 B / 23 insns) — Relocation: `lbl_8027FE70`
8. `fn_801a7358` (92 B / 23 insns) — Relocation: `lbl_80280108`
9. `fn_801a78d0` (92 B / 23 insns) — Relocation: `lbl_802801A8`
10. `fn_801a68c0` (100 B / 25 insns) — Relocation: `lbl_8027FFA0`
11. `fn_801a9934` (100 B / 25 insns) — Relocation: `lbl_80280558`

### Technical Mechanism:
All 11 functions implement particle formula time or random scaling using the pattern:
```cpp
(float)x_rand() * scale + offset;
```
ProDG 3.9.3 (GCC 2.95) implements `uint32_t` / `int32_t` to double conversion using the standard PowerPC double-bias trick:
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
- **The Core Issue:** In a natural isolated compile, GCC emits the 8-byte constant `0x4330000080000000` (`4503601774854144.0`) into a local object `.rodata` section. In retail, this literal was placed in a shared translation unit `.rodata` block and referenced by named symbol (`lbl_8027xxxx`).
- **Attempts Tested:** Declaring `extern const double lbl_...;` forces GCC to treat it as an external variable, emitting an indirect variable load rather than an inlined constant pool reference, which spills to stack and increases frame size by 8–16 bytes.
- **Resolution for Argon:** The code in `src/game/` for these 11 units is **100% instruction and register identical**. They pass verification immediately under `--allow-section-symbols` or once the corresponding 8-byte `.rodata` slice is attributed to the unit in `config/GJXP51/splits.txt`.

---

## 3. Category B: Store-Order Scheduling Ties (7 Units)

### Affected Units:
1. `fn_801630b4` (120 B / 30 insns, 28/30 match)
2. `fn_801b38b8` (116 B / 29 insns, 27/29 match)
3. `fn_8015ce34` (128 B / 32 insns, 21/32 match)
4. `fn_8015cf2c` (128 B / 32 insns, 21/32 match)
5. `fn_8015d024` (128 B / 32 insns, 21/32 match)
6. `fn_8019938c` (108 B / 27 insns, 25/27 match)
7. `fn_8019b7d4` (104 B / 26 insns, 17/26 match)

### Technical Details & Levers:
- **`fn_801630b4`**: Event constructor zeroing sequence. Zeroes offsets `+0x40, +0x48, +0x4c, +0x50` using `r9`. Retail emits store `+0x50` later; GCC's Haifa scheduler (`sched1`) prioritizes `+0x50` early due to register death weighting.
- **`fn_801b38b8`**: Stores `stfs 1108(r30)`, `stw 1492`, `stw 548`, `stfs 1104`. Haifa scheduler clusters float vs integer stores across execution units, sinking the `1108` store to the end.
- **`fn_8015ce34`, `fn_8015cf2c`, `fn_8015d024`**: Cluster of derived class constructors. In retail, Haifa scheduler alternates execution unit issues:
  $$\text{LSU } (stfs) \to \text{IU } (mr) \to \text{LSU } (stfs) \to \text{FPU } (fmr) \to \text{LSU } (stw) \to \text{FPU } (fmr)$$
  delaying the `stw` vtable store until after the float stores. ProDG local-alloc swaps `f0`/`f13` and the scheduler prioritizes the register-killing integer store `stw r9, 76(r30)`.
- **`fn_8019938c`**: Retail emits stores in order `0x3844, 0x3878, 0x384c`; compiler emits `0x384c, 0x3878, 0x3844` (interleaved float and int stores).
- **`fn_8019b7d4`**: Permuter discovered that chaining assignments (`*(+0x270) = (*(+0x268) = 0)`) moves `initialValue = 0` after the `+0x260` store, reaching score 10 in C mode.

---

## 4. Category C: Bool Idiom Materialization (3 Units)

### Affected Units:
1. `actor_damaged` (`fn_800D6BA4`, 68 B / 17 insns, 16/17 match)
2. `fn_80196c74` (108 B / 27 insns, 25/27 match)
3. `fn_801b2c84` (112 B / 28 insns, 23/28 match)

### Technical Details & Levers:
- **`actor_damaged`**: Retail materializes the health test into `r0` (`li r0, 1` ... `li r0, 0`) and sets `r3 = 0` before the test; compiler sinks `li r3, 0` after `cmpwi`. Furthermore, retail implements the bit test as `li 1 / slw / and.` while GCC strength-reduces `mask & (1 << kind)` to `srw / clrlwi`.
- **`fn_80196c74`**: Retail uses the carry-generating boolean sequence:
  ```asm
  subfic  r0, r3, 0
  adde    r3, r0, r3
  ```
  to materialize `r3 != 0`, whereas GCC emits standard `cmpwi / bne / li`.
- **`fn_801b2c84`**: Checks an object pointer across four enum cases (`0x1F, 0x1A, 0x1B, 0x1C`). Retail materializes the null test once into condition register CR7 using:
  ```asm
  subfic  r10, r9, 0
  adde    r0, r10, r9
  cmpwi   cr7, r0, 0
  ```
  and reloads `*p` across all enum cases. In standard C++, `if (p)` collapses to a branch before the switch.

---

## 5. Category D: Addressing & Instruction Count Ties (4 Units)

### Affected Units:
1. `fn_80194668` (108 B / 27 insns, compiled 112 B / 28 insns, 26/27 match)
2. `fn_80197a34` (124 B / 31 insns, compiled 128 B / 32 insns)
3. `fn_801b42ac` (116 B / 29 insns, compiled 112 B / 28 insns)
4. `fn_801ade40` (112 B / 28 insns, 18/28 match)

### Technical Details & Levers:
- **`fn_80194668`**: Vector member copy. Retail computes an intermediate base pointer:
  ```asm
  addi    r9, r31, 264
  ```
  and executes three indexed loads/stores. Explicit struct assignment emits direct displacements (26 insns), while temporary references overshoot to 28 insns.
- **`fn_80197a34`**: Three-word `radian3` copy from `this + 0x108`. Retail takes 7 instructions (source base `addi`, direct `r1` destination stores). GCC emits an extra destination `addi <dst>, r1, 8` (8 instructions total), leaving the unit exactly 1 instruction too long.
- **`fn_801b42ac`**: Retail keeps `zero` in callee-saved `f31` (`stfd`, 48-byte frame) across `std::max` and reuses it; compiler spills to argument slot and reloads into volatile `f13` (32-byte frame).
- **`fn_801ade40`**: Constant load order between float store at `+0x2d0` and `lbl_8028116C`. Permuter candidate `output-230-1` hoists the `+0x2d0` store above vtable setup and reuses `f1`.

---

## 6. Category E: Register-Matrix & Optimizer Propagation (3 Units)

### Affected Units:
1. `fn_80166f64` (84 B / 21 insns, 20/21 match)
2. `fn_80194550` (104 B / 26 insns, 25/26 match)
3. `fn_801a8544` (124 B / 31 insns, 30/31 match)

### Technical Details & Levers:
- **`fn_80166f64`**: Struct zeroing routine (15 fields across `0x00..0x38`). Retail has an explicit copy `mr r9, r3` and accesses fields through both `r9` and `addi r11, r9, 0x2c`. ProDG's optimizer propagates `r3` into all displacements and eliminates the redundant `mr r9, r3`.
- **`fn_80194550`**: Closest build 25/26 words. The only remaining mismatch is the scheduling of `mr r3, r30` vs `lis r9` before calling `fn_801AC824`.
- **`fn_801a8544`**: Particle formula evaluation. Suffers from the exact `allocno_compare` priority math tie documented in `fn_801a7a48-rescue-2026-11-13.md`: priority formulas for `f30` and `f31` evaluate to identical scores, and the presence of named external constants inverts the register allocation between threshold and particle time.

---

## 7. Recommended Action Plan for Argon

1. **Immediate Easy Wins (Category A — 11 Units)**:
   - Check `config/GJXP51/splits.txt` and identify `.rodata` slices containing `0x4330000080000000` at the target addresses (`lbl_8027xxxx`, `lbl_8028xxxx`).
   - Sponsoring these 8-byte `.rodata` slices into their respective unit splits will instantly promote all 11 units to `Matching`.
2. **Permuter Optimization (Category B — Units `fn_8019b7d4` & `fn_8019938c`)**:
   - Port the C-mode permuter candidate `output-10-1` for `fn_8019b7d4` back to C++ (removing the dummy `unsigned short` return type).
3. **Addressing Idioms (Category D — Units `fn_80194668` & `fn_80197a34`)**:
   - Experiment with taking a pointer to the inner struct (`const vector3* src = &this->m_vec;`) to force the generation of `addi r9, r31, offset` instead of direct displacement loads.
