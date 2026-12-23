---
unit: game/collision
symbol: CCollision
status: matched
score: 12/12
updated: 2026-12-22
levers: [mps-float, normalize in both branches, sym_fixups for defined members]
---

# collision

## Summary

`CCollision` (0x8011A958-0x8011B3A8), split from `collision_spatial_traversal_suite`. Matched.

## Attempts

- 2026-12-22: matched, 12/12 (DOL SHA-1 OK). Levers:
  - `CalculateUnitTangent`: the limit 1e-25 stays in f31 across both normalizations only when **each branch normalizes for
    itself** (156/156). One shared call after the branches gives a second load; a local passed to `Normalize` gives the register but
    loads it too early (50 lines differ).
  - Bounce: name the first product (`vector3 along = normal * dot; out -= along * 2.0f;`). Unnamed, the two stack slots swap.
  - `TargetPart`: an accessor that returns `T* const&` and takes `unsigned int` gives `lwzx r8,r11,r8`.
  - `Reset`: stores in the order target, source, vertex, edge, source part, material, target part, hit, material types.
  - The frame of `CalculateUnitTangent` needs `-mps-float` (8 bytes more with a saved f31).
- `.rodata`: the unit owns 0x8026DD80-0x8026DDA4. Then retail has the string "Blocking on an async load for CRC=%x." and a 0.0001 that no
  function here reads, so the constants of the last functions (0x8026DDD0-0x8026DDDC) are external.
- `GetSourcePosition__10CCollisionCFR7vector3` (0x800B6530) has the arguments of `CContact::MovePoint(out, start, movement)`; its symbol
  name is probably wrong. It is not renamed.
