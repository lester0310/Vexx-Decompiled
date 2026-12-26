---
unit: game/nav_node
symbol: nav_node
status: matched
score: 11/11
updated: 2026-12-23
levers: [deferred-inline-constant-order, real-property-table]
---

# nav_node

## Summary

`CNavNode`: a navigation node, with its property table. Range 0x80076C80-0x8007709C.

## Attempts

- 2026-12-23: the constants were in another order until the small functions became deferred inlines (`#pragma implementation` and `#pragma interface`). `verify_unit.py --all` → 11/11 OK, `asmcheck.py` 0, DOL SHA-1 OK.
- 2026-12-26: The compiler writes the method table of CNavNode; the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 11 of 11 functions exact.

## Blockers

None.

## Sources

- Split out of `scene_materials_navigation_suite`: [its history](../scene_materials_navigation_suite/index.md).
- Levers: section "Materials, navigation and post effects" of the [playbook](../../evidence/compiler-lever-playbook.md).
- First draft: [note](../scene_materials_navigation_suite/2026-12-23-materials_paths.md).

The source file was `nav_node.cpp` until 2026-12-26; it is `NavNode.cpp` now.
