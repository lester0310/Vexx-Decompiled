---
unit: game/collision_geometry
symbol: CCollisionGeometry
status: matched
score: 5/5
updated: 2026-12-22
---

# collision_geometry

## Summary

The tests of `CCollisionGeometry` (0x8011B3A8-0x8011CFC0). Matched. `collision_geometry_parts` holds the rest of the class.

## Attempts

- 2026-12-22: matched, 5/5 (DOL SHA-1 OK), with `-mps-float`. Levers:
  - The matrix inverse is `InvertSRT` from `fn_8018ca1c`, unchanged.
  - The results for the bone's space are named locals. As unnamed arguments, their stack slots are used again (170 of 612 instructions differ).
  - `return closestPart >= 0;` repeats the comparison. A `bool` for it gives `srwi.`.
  - `ClosestPartWhichIntersectsSphere`: `bone *= bind` with an inline `operator*=` (or any reference to `bone`) keeps a second pointer to the
    matrix. A direct `bone = Multiply(bone, bind)` does not.
  - An `__asm__` label on a member function that the file also defines makes the compiler stop without a message or an object.
