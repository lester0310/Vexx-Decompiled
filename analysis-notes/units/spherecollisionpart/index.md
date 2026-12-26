---
unit: game/collision_cylinder_damage_bridge
symbol: collision_cylinder_damage_bridge
status: matched
score: 22/22
updated: 2026-12-22
levers: [local const float declared one block earlier, named dot product]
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

- 2026-12-22: matched, 22/22, from playbook row "Two FPR quantities swap" (`fn_801ae710`). `const float limit = -0.0001f;` is declared
  before the `if`, one block above its only use. The first scheduling pass then does not see the `lis` of the constant in the hot block, and
  `local-alloc.c` (`update_equiv_regs`) puts it back just before the use. That is the one more instruction that `center.z` needed: the tie
  gives f10 to `center.x`. The dot product also has to be a named variable, or the branch that clears the result becomes
  `mfcr`/`rlwinm`. Not enough: single-pass loops around any part of the calculation (12 forms, none fixes the swap), or the limit as a
  non-const local or a by-value parameter. The unit owns .rodata 0x8026E3C0-0x8026E48C, with two copies of the x_debug.hpp strings, so the
  original most likely had three source files here.
- 2026-12-26: the unit was split into its original files, because retail has one block of `x_debug.hpp` strings for each: `GroundInfo`, `OctreeCollisionPart` and `SphereCollisionPart`, now on the shared classes. All functions stay exact.
- 2026-12-26: the class has a header of its own and the compiler writes its method table, linked as `SphereCollisionPart_table`. `verify_unit.py` → 10/10, main.dol identical.
