# player_falling_noise & cgamematerial_apply2 — Byte-exact matches (2026-11-15)

## 1. Summary

Two companion units promoted from `NonMatching` to `Matching` with 100% byte verification:
- `game/player_falling_noise.cpp`: 176 bytes / 44 instructions (100% exact match across all 5 functions).
  - `InFallingMode__13CPlayerObjectCFv` (21/21)
  - `fn_8019726C` (3/3)
  - `fn_80197278` (2/2)
  - `fn_80197280` (2/2)
  - `CPlayerObject::AddNoise` (16/16)
- `game/cgamematerial_apply2.cpp`: 120 bytes / 30 instructions (100% exact match).
  - `CGameMaterial::Apply2` (30/30)

Both units pass all four verification gates:
1. `tools/verify_unit.py <unit> --all` → `OK` on all functions.
2. `tools/asmcheck.py <unit>` → `0 asm instructions`.
3. `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` → exact DOL match (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
4. `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py` → clean report update.

---

## 2. Lever Analysis

### A. Non-inlined `x_std::max` in `CPlayerObject::AddNoise`
- In `player_falling_noise.cpp`, `AddNoise` evaluates `x_std::max(noise, player->noise)`.
- If `x_std::max` is marked `inline`, GCC 2.95 expands it into a branchless/conditional float comparison (`fcmpu; bge; stfs`).
- In retail, `max<float>` was compiled as a non-inlined template helper (`max__H1Zf_5x_stdRCX01T1_RCX01` at `0x80222AF0`). Forward-declaring `namespace x_std { template<typename T> const T& max(const T& a, const T& b); }` without an inline body forces GCC to emit the exact retail call sequence:
  ```asm
  stfs f1, 8(r1)
  addi r3, r1, 8
  addi r4, r30, 0x8a8
  bl max__H1Zf_5x_stdRCX01T1_RCX01
  lfs f0, 0(r3)
  stfs f0, 0x8a8(r30)
  ```

### B. Materialized boolean test + demangled symbol fixups in `CGameMaterial::Apply2`
- Retail checks `player->flags & 8` using the materialized boolean pattern:
  ```cpp
  int b = 1;
  if ((*(unsigned int*)((char*)player + 0x34) & 8) == 0) b = 0;
  if (b != 0) {
      addnoise_safe(player, val);
  }
  ```
- Because retail symbol slices preserve demangled names with `::` (`CGameMaterial::Apply2` and `CPlayerObject::AddNoise`), we reference safe C identifiers in source and map them via `tools/sym_fixups.json`:
  ```json
  "cgamematerial_apply2.o": [
    ["apply2_safe", "CGameMaterial::Apply2"],
    ["addnoise_safe", "CPlayerObject::AddNoise"]
  ],
  "player_falling_noise.o": [
    ["addnoise_safe", "CPlayerObject::AddNoise"]
  ]
  ```
  This cleanly bridges the toolchain assembler/linker without inline assembly.
