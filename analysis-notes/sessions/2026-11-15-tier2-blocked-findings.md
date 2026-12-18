# Analysis Findings: Non-Matching Units from Tier 2 (Short Helpers & Accessors, 132B - 160B)

During the Tier 2 decompilation sweep on 2026-11-15, **26 units** were fully matched and promoted to `Matching`. The remaining **18 units** were reverse-engineered to clean ISO C++98, but failed byte/relocation parity due to established compiler and toolchain properties.

This document classifies and records the exact root causes for these 18 blocked units.

---

## 1. Store-Order Scheduling Ties (5 Units)

### Affected Units:
- `fn_80198ccc` (140 B / 35 insns)
- `fn_8019ec60` (144 B / 36 insns)
- `fn_801b0078` (144 B / 36 insns)
- `fn_80194ca0` (152 B / 38 insns)
- `fn_80197cd8` (160 B / 40 insns)

### Mechanism & Diagnostic Details:
- **`fn_80198ccc`**: Post-`fn_800D1EE8`, `stw r0, 0xfbc(r30)` and `lwz r8, 0xa4(r30)` tie on Haifa scheduler priority. ProDG schedules the store `0xfbc` before loading the limb chain, or inverts the load of `0xa4` across `0xfbc` (companion issue to `fn_80198a50`).
- **`fn_8019ec60`**: Retail schedules `mr r4, r30` before storing `&lbl_802B6CC0` to `0x260(r30)` and `arg` to `0x268(r30)`. In pure C++, GCC prioritizes both stores before the parameter move or inverts the store order with `0x268` before `0x260`.
- **`fn_801b0078`**: Factory helper initializing object fields at `+0x260`, `+0x3b2`, `+0x3b3`, and member fields at `+0x580..+0x598`. Sched1 orders zero-stores (`+0x598` vs `+0x580..+0x58c`) in a way that ties priority on independent memory slots.
- **`fn_80194ca0`**: Direction vector calculation. The store of the returned 3-word `vector3` to `phys + 0x1c` emits words in order `+0x1c, +0x24, +0x20` (X, Z, Y) in retail vs compiler's `+0x1c, +0x20, +0x24` (X, Y, Z).
- **`fn_80197cd8`**: Flag-dependent dispatch (`flags & 1` -> 100, `flags & 2` -> 101). Sched1 orders the setup of virtual call argument (`r4`) and vtable load (`lwz r9`) differently across branches.

---

## 2. Register-Matrix & FPR Priority Ties (7 Units)

### Affected Units:
- `fn_801a6930` (140 B / 35 insns)
- `fn_801958e8` (144 B / 36 insns)
- `fn_80199df8` (132 B / 33 insns)
- `fn_801a77a8` (132 B / 33 insns)
- `fn_801b36a0` (132 B / 33 insns)
- `fn_801a87bc` (136 B / 34 insns)
- `fn_8019863c` (156 B / 39 insns)

### Mechanism & Diagnostic Details:
- **`fn_801a6930`, `fn_801a77a8`, `fn_801a87bc`**: Belong to the closed `register-matrix (FPR)` class documented in `fn_801a7a48-rescue-2026-11-13.md`. Two simultaneous live float temporaries (`thresh` vs `*(float*)(p+0x108)`) across call blocks have identical loop-depth reference counts and live lengths, causing GCC 2.95's global allocator `allocno_compare` to allocate them to `f31`/`f30` in reverse of retail.
- **`fn_801958e8`**: On `res != 0`, retail loads `lwz r4, 0xa38(r31)` into `r4` for comparison; pure C++ allocates `r0` for comparison or hoists the float constant load before `0xa40` store.
- **`fn_80199df8`**: Nine-constant field initializer. Retail loads `self` into `r9` via `mr r9, r3` and interleaves stores; compiler keeps `self` in `r3`.
- **`fn_801b36a0`**: Retail compares volatile FPR `f1` across a call to `fn_801D3288` without reloading or spilling.
- **`fn_8019863c`**: Retail copies `newPos = *pos` using GPRs before subtracting `lbl_8027CF60` into `f0`. The register assignment of the stack pointer vs data registers ties in local-alloc (`r11/r9` vs `r9/r11`).

---

## 3. Bool Idiom Materialization (4 Units)

### Affected Units:
- `fn_80196a84` (140 B / 35 insns)
- `fn_8019ed20` (148 B / 37 insns)
- `fn_80195978` (152 B / 38 insns)
- `fn_801955c8` (156 B / 39 insns)

### Mechanism & Diagnostic Details:
- **`fn_80196a84` & `fn_8019ed20`**: Contain the classic retail pattern `subfic r10, r3, 0; adde r0, r10, r3; mr r9, r3; cmpwi cr7, r0, 0` for caching pointer validity across enum checks.
- **`fn_80195978`**: Materializes `fcmpu cr7` equality bit using `mfcr r0 / extrwi r0, r0, 1, 30` in retail for testing two float fields against `lbl_8027CDC4`, which the compiler combines into branch logic.
- **`fn_801955c8`**: Retail emits `fcmpu; cror un, eq, lt; bso` for negated floating-point guard branch before testing secondary condition.

---

## 4. Frame-Size & Codegen Spill Discrepancies (2 Units)

### Affected Units:
- `fn_80196d60` (140 B / 35 insns)
- `fn_801895c8` (160 B / 40 insns)

### Mechanism & Diagnostic Details:
- **`fn_80196d60`**: Retail frame is 0x30 vs compiler 0x28 with identical saved registers (`f31`, `r31`, LR).
- **`fn_801895c8`**: Vector interpolation `v37ec + (v37e0 - v37ec) * scale`. GCC aggressively overlaps vector subtractions and additions into registers without storing back intermediate stack results, resulting in 38 instructions vs retail's 40 instructions with 3 local vector spills.
