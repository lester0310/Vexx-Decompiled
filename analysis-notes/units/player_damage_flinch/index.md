---
unit: game/player_damage_flinch
symbol: fn_80185E04
status: matched
score: 273/273
updated: 2026-12-17
levers: [engine-math-inlines, early-return-abs-compare, return-assignment-pointer, rodata-ownership]
---

# player_damage_flinch

## Summary

`fn_80185E04` (1092 B, `-mps-float`). Two virtual bone-matrix fetches
(`this+144` → vtable slot at +56), `ClearTranslation()` on both,
`m2.InvertSRT()`, `m1 = MulAffinePS(m2, m1)`, and
`return &(*(matrix4*)(d + 3768) = m1)`.

## Attempts

- 2026-12-08..17: hand-written `Invert()` held at 90/273 (same size).
- 2026-12-17: **matched 273/273** (all gates: verify_unit, DOL SHA,
  asmcheck 0). Levers:
  1. `matrix4::InvertSRT` taken from the engine's own
     the engine matrix inlines:
     `if (x_abs(Determinant) < 0.0001f) return false;` gives retail's
     `fmr; fcmpu 0; bge; fneg; fcmpu eps; blt` (the `>=` form gave
     `cror/bns`).
  2. Vexx's copy differs from the reference in one way: the determinant's
     three cofactors are locals computed from `M` (`c0`, `c1`, `c2`) and
     reused for `M[0][0]`, `M[1][0]`, `M[2][0]`, which keeps them in
     f25–f27 as retail does. The pure reference (everything from `Src`) is
     1052 B; determinant from `M` without locals is 1104 B.
  3. The function returns `matrix4*` (`return &(*(matrix4*)(d+3768) = m1)`):
     retail leaves `d+3768` in r3, which fixes the tail copy registers.
  4. `.rodata start:0x8027C240 end:0x8027C24C` (0.0f, 0.0001f, 1.0f) added
     to the split.

## Blockers

None.

## Sources

- Engine matrix inlines (`InvertSRT`, `ClearTranslation`, `x_abs`)
- `src/game/player_damage_burn.cpp` (sibling, `MulAffinePS`)
