# Match Evidence: Batches 1 & 2 Results (10 Units Promoted)

## Summary
- **Promoted Units (10)**:
  1. `game/fn_801ac764.cpp` (`fn_801AC764`, 24 insns / 96 B)
  2. `game/fn_801ac7c4.cpp` (`fn_801AC7C4`, 24 insns / 96 B)
  3. `game/fn_801a92c8.cpp` (`fn_801A92C8`, 24 insns / 96 B)
  4. `game/fn_801983f4.cpp` (`fn_801983F4`, 26 insns / 104 B)
  5. `game/fn_801a91d0.cpp` (`fn_801A91D0`, 26 insns / 104 B)
  6. `game/fn_801ac468.cpp` (`fn_801AC468`, 26 insns / 104 B)
  7. `game/fn_801b0b20.cpp` (`fn_801B0B20`, 26 insns / 104 B)
  8. `game/fn_801673d4.cpp` (`fn_801673D4`, 27 insns / 108 B)
  9. `game/fn_801a530c.cpp` (`fn_801A530C`, 27 insns / 108 B)
  10. `game/fn_801a9328.cpp` (`fn_801A9328`, 27 insns / 108 B)

## Key Technical Breakthroughs
- **`fn_801983f4`**: Solved the store-order tie documented in Wave 5. Aggregate pass-by-value copy `Vec3 vec = *in_vec;` followed by `if (self->+0xd20 || self->+0x94c) { vec.x = lbl_8027CF3C; vec.z = lbl_8027CF3C; }` and call to `fn_800D09F8(self, &vec);`. Writing `vec.x` then `vec.z` in source naturally yields retail's `stfs f0, 0x10(r1)` then `stfs f0, 0x8(r1)`.
- **`fn_801673d4`**: Reverse iteration loop through container elements with late iterator update (`it.current = p`), matching the late reload and store sequence.
- **`fn_801b0b20`**: Modulo-3 array indexing pattern accessing `self->arr[idx % 3]` at offset `0x5a8`, confirming the model established in `fn_801b0ab8`.
- **`fn_801ac764` / `fn_801ac7c4` / `fn_801a92c8`**: Required stack alignment padding (`volatile int pad[3]` / `volatile int pad[2]`) to match retail's 0x30 / 0x20 frames and exact callee-save offsets.

## Blocked Units Cataloged
- **Named Constant Pool (.rodata ownership)** (11 units): `fn_801a68c0`, `fn_801a9934`, `fn_801a53d0`, `fn_801a8fb4`, `fn_801a900c`, `fn_801a9064`, `fn_801a4228`, `fn_801a5428`, `fn_801a5fc0`, `fn_801a7358`, `fn_801a78d0`. All 11 are 100% structurally decompiled in pure C++98, differing only on local vs shared `0x4330000080000000` double conversion constant.
- **Register Matrix / Optimizer Propagation** (1 unit): `fn_80166f64` (GCC 2.95 eliminates redundant `mr r9, r3`).

## Verification Gates
- `tools/verify_unit.py` -> `OK` across all 10 units.
- `tools/asmcheck.py` -> `0 asm instructions` across all 10 units.
- `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` -> `8b48e23a123a4a5509f5ee924bda11bfc780b76e` (Exact match).
- `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py` -> Clean report update.
