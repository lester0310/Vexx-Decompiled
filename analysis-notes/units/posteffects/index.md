---
unit: game/post_effects
symbol: post_effects
status: matched
score: 10/10
updated: 2026-12-23
levers: []
---

# post_effects

## Summary

`CPostEffects`: the full-screen effects that one level owns. Adds, removes, deletes and switches them, and takes an added effect from every other level. Range 0x8007B340-0x8007B84C.

## Attempts

- 2026-12-23: split as written; it has no constants. `verify_unit.py --all` → 10/10 OK, `asmcheck.py` 0, DOL SHA-1 OK.

## Blockers

None.

## Sources

- Split out of `scene_materials_navigation_suite`: [its history](../scene_materials_navigation_suite/index.md).
- Levers: section "Materials, navigation and post effects" of the [playbook](../../evidence/compiler-lever-playbook.md).
- First draft: [note](../scene_materials_navigation_suite/2026-12-23-materials_effects.md).

The source file was `post_effects.cpp` until 2026-12-26; it is `PostEffects.cpp` now.
