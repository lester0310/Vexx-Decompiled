---
unit: game/collision_cylinder_damage_bridge
symbol: collision_cylinder_damage_bridge
status: near-match
score: 21/22
updated: 2026-12-22
levers: []
---

# collision_cylinder_damage_bridge

## Summary

Ground info, octree collision part and sphere collision part.

## Attempts

- 2026-12-21: Wrote all functions; -mps-float. Open: fn_801231F8 62/71, center.x and center.z swap f9 and f10 (center.z has the shorter live range in local-alloc; retail needs it equal or longer). About 2,000 forms tried. Levers: a reset() inline in the constructor puts the first store before the constants; height through an inline accessor gives the second temporary its own stack slot; name the difference before building the vector (float drop = top - point.y) to keep the copied y register. .rodata when done: 0x8026E40C-0x8026E48C plus 0x8026E3C0. Result: 21/22.
- 2026-12-22: still 21/22. PS2 names: `fn_801231F8` is `CSphereCollisionPart::FindCollision`, and everything after the first
  `fn_8011B008` (`CCollision::Reset`) is the separate function `FinalizeRayCollisionWithSphere(collision, start, motion, center)`,
  inline here. Written in that shape, with 241 combinations of vector subtraction, dot product, result test and early return: none
  changes the swap, best 62/71.

## Blockers

- `fn_801231F8`, f9/f10. The local allocator gives f10 to the shorter live range. After the first scheduling pass
  `center.x` lives 5 instructions and `center.z` lives 4, so `center.z` goes first. A tie is enough for retail's choice, because
  the lower number (`center.x`) wins it. Either of these gives a tie: the `start.y - center.y` subtraction is
  scheduled before the load of `center.x` (now it has one cycle less priority), or one more instruction stands between the load of
  `center.z` and its subtraction, such as the store of the x difference before the load of -0.0001f.
