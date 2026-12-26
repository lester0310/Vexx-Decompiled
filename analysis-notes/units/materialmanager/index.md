---
unit: game/material_manager
symbol: material_manager
status: open
score: 70/70
updated: 2026-12-24
levers: [shared loop counter, return type of a callee, initialiser lists, out-of-line inline members]
score: 65/70
updated: 2026-12-24
levers: []
---

# material_manager

## Summary

Textures, render stages, materials and their manager. All 70 functions have a body.

## Attempts

- 2026-12-24: 34/70 to 67/70 (`check.py`). New bodies: `CUVModifier::Update`, both `CMaterialManager::Load`, `LoadImageFile`, `DeferredBegin`, `DeferredEnd`, `GetTextureFromMaterial`, `LoadTexture`. The levers are in the playbook, "Links, pre-cache lists and materials".
- 2026-12-24: 67/70 to 70/70 (`check.py`). `LoadImageFile` 3 to 0: `ReadyBitmap` is one inline function that tests its own local; with a helper for the registration the compiler tests a copy of the pointer again.
  `fn_800715D4` 29 to 0: nested `if`s with the two assignments repeated in each branch and a separate result. `fn_80074AB8` 10 to 0: the PS2 function has the store of `stageCount` twice; its order of the stores is exact.
- 2026-12-26: the file owns more of its data: .rodata 0x80260A90-0x80260C90 (was 0x80260B10-0x80260C68). `verify_unit.py` -> 70/70 functions, `main.dol` identical.
- 2026-12-26: The compiler writes the method tables of five classes (material manager, render stage, textures); the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 70 of 70 functions exact.

## Blockers

- No `.rodata` range in `splits.txt` yet: `verify_unit.py` reports FAIL with `reloc=None/None` for the functions with literals.

## Sources

- `enemies_world_combat_tail` uses `materials_textures_types.hpp` too: compile it after a change there.
Textures, render stages, materials and their manager.

## Attempts
- 2026-12-24 (constants): the unit owns `.rodata` 0x80260B10-0x80260C68 in `splits.txt`; every word equals retail and `verify_unit.py` gives 65/70.
  Fixed: 2 pi was wrong by one bit (`6.2831855f`), and `GetFrameInfo` sets `fraction = 1.0f` first (order of the constants). `CBaseTexture(x_bitmap*)` stands after `CUVModifier::Update`.
  The five strings from 0x80260C68 ("_diswater", "_uv_", "_uva_", "atl", "ttf") come after the constants of the late inline functions, so they are read by their labels.
  The code blocks it: `fn_800711DC` (4 of 162 instructions differ), `fn_800715D4` (29 of 123), `fn_80071D64` (3 of 154), `LoadImageFile` (3 of 285), `fn_80074AB8` (10 of 15).

The source file was `material_manager.cpp` until 2026-12-26; it is `MaterialManager.cpp` now.
