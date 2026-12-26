---
unit: game/collision_subspace
symbol: fn_80122884
status: matched
score: 101/101
updated: 2026-12-22
levers: [mps-float, reused result variable, load order]
---

# collision_subspace

## Summary

`CCollisionSubspace::SetActors` and `CCylinderCollisionPart::SignedDistanceToBoundary` (`fn_80122884`; the PS2 build has the same function under that name).

## Attempts

- 2026-12-22: matched, 15/15 and 86/86. Three changes: `-mps-float` (the frame was 8 bytes short with one saved FPR);
  `distance` holds the squared horizontal length before it holds the result; and that line comes before the heights
  above and below. With the last two the scheduler loads `point.Z` before `size.Y`, so 0.5 is multiplied into the radius
  first and `size.X` keeps f31. About 1,100 forms without them stayed at 79/86. The unit owns .rodata 0x8026E304-0x8026E30C.

The source file was `collision_subspace.cpp` until 2026-12-26; it is `CollisionSubspace.cpp` now.
