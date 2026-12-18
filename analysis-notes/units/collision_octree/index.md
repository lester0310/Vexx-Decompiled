---
unit: game/collision_octree
symbol: __16CCollisionOctree, _._16CCollisionOctree, UseCachedNodes__16CCollisionOctreei
status: matched
score: 14/14 functions
updated: 2026-12-17
levers: [symbol-name-fixup]
---

# collision_octree

## Summary

`CCollisionOctree` methods. The unit was `Matching` and the DOL SHA-1 passed,
but `verify_unit` failed 3 functions on relocation names only (identical
bytes).

## Attempts

- 2026-12-17: Fixed the three relocation-name mismatches:
  - Constructor and destructor referenced the vtable as `_vt.16CCollisionOctree`
    (our GCC name) vs `lbl_802B1028` in retail. Renamed the retail symbol in
    `config/GJXP51/symbols.txt` to its real name `_vt.16CCollisionOctree`
    (size 0x18; nothing in `src/` used the old label).
  - `UseCachedNodes` calls `__builtin_new` (what GCC 2.95 emits for `new`) vs
    retail `__nw__FUi`. Added `collision_octree.o: __builtin_new → __nw__FUi`
    to `tools/sym_fixups.json`, as six other units already do.
  - Result: verify 14/14 OK, asmcheck 0, DOL SHA-1 OK; all 11 collision
    Matching units still verify.

## Sources

- `tools/sym_fixups.json`, `tools/symfix.py`
