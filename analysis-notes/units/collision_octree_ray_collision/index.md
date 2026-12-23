---
unit: game/collision_octree_ray_collision
symbol: fn_80120284
status: matched
score: 1/1
updated: 2026-12-22
---

# collision_octree_ray_collision

## Summary

The test of one octree face against a ray (0x80120284-0x801213C0, 4412 bytes). Matched. `collision_octree_face.hpp` holds the test of a point against
the three edges, which the sphere test uses too.

## Attempts

- 2026-12-22: matched, 1103/1103 (DOL SHA-1 OK), with `-mps-float`. Levers:
  - `vector3 projected;` is declared at the top of the function and goes to the edge test by reference (as a value: 3/1103).
  - `movement * fraction + start`, not `start + movement * fraction`.
  - The result is stored in the order normal, fraction, point.
