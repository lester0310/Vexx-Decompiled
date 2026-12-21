---
unit: game/collision_octree_unload
symbol: unload__16CCollisionOctree
status: matched
score: 117/117
updated: 2026-12-21
levers: [local class view, destructor symbol fixup]
---

# unload__16CCollisionOctree

## Attempts

- 2026-12-21: rewritten with real `delete` / `delete[]` on a unit-local view of the class.
  Offset 20 is an array of separately allocated blocks, freed one by one. When the node array exists
  its nodes are unlinked first (`fn_80247928`), otherwise only the root is deleted.
  `tools/sym_fixups.json` maps the two destructor names. `verify_unit.py` → `117/117`.

## Blockers

- None (resolved 2026-12-21).
