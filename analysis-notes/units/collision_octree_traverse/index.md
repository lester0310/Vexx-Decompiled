---
unit: game/collision_octree_traverse
symbol: fn_8011F39C
status: matched
score: 185/185
updated: 2026-12-21
levers: [box constructor inline, signed char counters, own rodata]
---

# fn_8011F39C

## Attempts

- 2026-12-21: rewritten; the old placeholder was a recursive box test, which is not what this
  function does. It is a member of `CCollisionOctree` that uses the cached node list when it can and
  otherwise walks the tree. `CBox box(cast)` through an inline constructor keeps the box address in
  `r30`. The cache test compares `m_nodes == m_finish` in that order. `verify_unit.py` → `185/185`.

## Blockers

- None (resolved 2026-12-21).
