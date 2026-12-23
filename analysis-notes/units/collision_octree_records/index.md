---
unit: game/collision_octree_records
symbol: fn_8011D854
status: matched
score: 3/3
updated: 2026-12-22
levers: [unsigned bit-field accessors on packed bytes]
---

# collision_octree_records

## Summary

Octree bounds, and loading of faces and nodes from the little-endian file (0x8011D718-0x8011DAD4), split from
`collision_spatial_traversal_suite`. Matched. PS2 names: `CBounds::Build`, `CFace::Load`, `CCollisionOctreeNode::Load`.

## Attempts

- 2026-12-22: matched, 3/3 (DOL SHA-1 OK). Read every packed field through a full 32-bit read and mask it
  (`Header() & 0xFFFF`, `FaceList() >> 24`): the compiler drops the unused bytes. Reading single bytes gave 22/39 in `fn_8011DA38`.
