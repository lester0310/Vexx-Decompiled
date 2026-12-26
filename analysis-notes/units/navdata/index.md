---
unit: game/nav_data
symbol: nav_data
status: matched
score: 29/29
updated: 2026-12-23
levers: [return-instead-of-break, inline-frame-spacer, static-initializer, shared-loop-counter]
---

# nav_data

## Summary

`CNavData`: the navigation graph of a level, its A* path search and the test of whether a link is blocked. Range 0x800756FC-0x800769AC.

## Attempts

- 2026-12-23: `GetConnectedNodes` leaves its loop with `return count;` (`fn_800756FC`), `fn_80075C0C` shares one `int i` between two loops, and the distance test of `fn_80075FF0` is an inline function with its own vector.
  `lbl_803078FC` is a float with a run-time initializer, which gives the static initializer and its constructor stub. `verify_unit.py --all` → 29/29 OK, `asmcheck.py` 0, DOL SHA-1 OK.
- 2026-12-26: the file owns more of its data: .rodata 0x80260C90-0x80260DB8 (was 0x80260D04-0x80260DB8). `verify_unit.py` -> 29/29 functions, `main.dol` identical.
- 2026-12-26: The compiler writes the method table of CNavData; the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 29 of 29 functions exact.

## Blockers

None.

## Sources

- Split out of `scene_materials_navigation_suite`: [its history](../scene_materials_navigation_suite/index.md).
- Levers: section "Materials, navigation and post effects" of the [playbook](../../evidence/compiler-lever-playbook.md).
- First draft: [note](../scene_materials_navigation_suite/2026-12-23-materials_paths.md).

The source file was `nav_data.cpp` until 2026-12-26; it is `NavData.cpp` now.
