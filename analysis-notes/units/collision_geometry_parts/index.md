---
unit: game/collision_geometry_parts
symbol: CCollisionGeometry
status: matched
score: 13/13
updated: 2026-12-22
levers: [return the added part, empty base class]
---

# collision_geometry_parts

## Summary

The part list of `CCollisionGeometry` (0x8011CFC0-0x8011D718), split from `collision_spatial_traversal_suite`. Matched. The split at
0x8011CFC0 is for the work only: the original file also has the five functions before it (`collision_geometry`).

## Attempts

- 2026-12-22: matched, 13/13 (DOL SHA-1 OK), with `-mps-float`. Levers:
  - The functions that add a part **return** it: the last read of the part is then in r3, not r9.
  - The empty allocator base class takes the first 4 bytes, so members start at 4.
  - `RemovePart`: take the reference to the list after the test for a negative index.
  - `ContainsPoint`: `for (int i = 0; !inside && i < size(); ++i)`, with the result assigned in each round.
