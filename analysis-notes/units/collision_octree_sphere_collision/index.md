---
unit: game/collision_octree_sphere_collision
symbol: fn_801213C0
status: matched
score: 1/1
updated: 2026-12-22
---

# collision_octree_sphere_collision

## Summary

The test of one octree face against a moving sphere (0x801213C0-0x80121D98, 2520 bytes). Matched. Shares `collision_octree_face.hpp` with the ray test.

## Attempts

- 2026-12-22: matched, 630/630 (DOL SHA-1 OK), with `-mps-float`. Levers:
  - `contacts[i].Fraction()` (an inline accessor) and not `contacts[i].m_fraction`: retail then keeps a copy of the frame pointer in a saved register.
    That leaves none for the address of `testVertex`, which reload computes again (`addi r9,r1,56`) before each use. 373 to 30 lines.
  - `const int next = (i + 1) % 3;`: without `const` the value is in `r10` and not in `r0`.
  - `cast.m_movement` is written out. A local reference to it loads the components again.
  - `fraction` is 0 from the start of the function.
