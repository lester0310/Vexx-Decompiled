---
unit: game/nav_link
symbol: nav_link
status: matched
score: 12/12
updated: 2026-12-23
levers: [real-property-table]
---

# nav_link

## Summary

`CNavLink`: a link between two navigation nodes, with its property table. Range 0x800769AC-0x80076C80.

## Attempts

- 2026-12-23: exact after the property table `lbl_80260E70` was defined in the file, so that it owns its `.rodata`. `verify_unit.py --all` → 12/12 OK, `asmcheck.py` 0, DOL SHA-1 OK.
- 2026-12-26: The compiler writes the method table of CNavLink; the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 12 of 12 functions exact.

## Blockers

None.

## Sources

- Split out of `scene_materials_navigation_suite`: [its history](../scene_materials_navigation_suite/index.md).
- Levers: section "Materials, navigation and post effects" of the [playbook](../../evidence/compiler-lever-playbook.md).
- First draft: [note](../scene_materials_navigation_suite/2026-12-23-materials_paths.md).

The source file was `nav_link.cpp` until 2026-12-26; it is `NavLink.cpp` now.
