---
unit: game/material_manager
symbol: material_manager
status: open
score: 70/70
updated: 2026-12-24
levers: [shared loop counter, return type of a callee, initialiser lists, out-of-line inline members]
---

# material_manager

## Summary

Textures, render stages, materials and their manager. All 70 functions have a body.

## Attempts

- 2026-12-24: 34/70 to 67/70 (`check.py`). New bodies: `CUVModifier::Update`, both `CMaterialManager::Load`, `LoadImageFile`, `DeferredBegin`, `DeferredEnd`, `GetTextureFromMaterial`, `LoadTexture`. The levers are in the playbook, "Links, pre-cache lists and materials".
- 2026-12-24: 67/70 to 70/70 (`check.py`). `LoadImageFile` 3 to 0: `ReadyBitmap` is one inline function that tests its own local; with a helper for the registration the compiler tests a copy of the pointer again.
  `fn_800715D4` 29 to 0: nested `if`s with the two assignments repeated in each branch and a separate result. `fn_80074AB8` 10 to 0: the PS2 function has the store of `stageCount` twice; its order of the stores is exact.

## Blockers

- No `.rodata` range in `splits.txt` yet: `verify_unit.py` reports FAIL with `reloc=None/None` for the functions with literals.

## Sources

- `enemies_world_combat_tail` uses `materials_textures_types.hpp` too: compile it after a change there.
