---
unit: game/player_health_drain
symbol: fn_80187280
status: matched
score: 360/360
updated: 2026-12-18
levers: [const-local-rodata-pool-order, rotatey-inline, radian-macro-constant, chained-identity, inline-bone-getter, const-ref-position, rodata-ownership, sym-fixups]
---

# player_health_drain

## Summary

`fn_80187280` (1440 B, `-mps-float`). Identity on the bone matrix at
`this+3768`; rotate two probe vectors by the (lazily refreshed) bone at
`this+328`; sphere probe from `pos + v1` along `v2` (radius 0.2); on a hit,
`RotateY(RADIAN((0.7 - dist) * 100))`; then `bone = b * bone`, return `&bone`.

## Attempts

- 2026-12-17: hand reconstruction held at 186/360 (same size).
- 2026-12-18: **matched 360/360** (all gates: verify_unit, DOL SHA,
  asmcheck 0). Levers, in order of gain:
  1. `.rodata` pool order (retail: 0.2, 0.7, 0.0, 1.0, -0.3, -0.7, 100,
     pi/180): `const float radius = 0.2f; const float reach = 0.7f;` as the
     first statements. A `const` local creates its pool entry at the
     declaration but is folded at the uses; a plain local holds the value in
     callee-saved FPRs instead.
  2. Degree constant is `RADIAN(x)` = `x * (PI / 180.0f)` from the engine math
     `x_math.hpp` (bits `3c8efa35`); the literal `0.0174533f` is `3c8efa39`.
  3. Angle block is engine `matrix4::RotateY` (`if (Ry == 0.0f) return;`,
     `T.Identity()`, then `fn_802213BC(&Result, &T, this); *this = Result;`).
     Using an inline by-value `operator*` adds a copy (1604 B).
  4. Identity is two chained assignments: off-diagonals `= 0.0f` (row-major
     chain) then `M[0][0] = M[1][1] = M[2][2] = M[3][3] = 1.0f`. The engine's
     `Zero()` + ones leaves dead diagonal stores.
  5. Inline `GetBone(d)` (refresh, then return `*(matrix4*)(d+328)`) called
     per rotate: 247 → 281.
  6. `const vector3& pos = *(const vector3*)(d + 72); vector3 p = pos + v1;`
     : 281 → 356 (instruction-identical).
  7. `.rodata start:0x8027C268 end:0x8027C288`, and `tools/sym_fixups.json`
     entries for the gcc-2.95 manglings of `Refresh`, `SourcePosition`,
     `FindClosestBlockingCollisionFromSphere` → 360/360.

## Blockers

None.

## Sources

- Engine matrix inlines and `RADIAN`
