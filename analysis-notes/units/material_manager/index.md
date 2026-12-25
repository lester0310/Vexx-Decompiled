---
unit: game/material_manager
symbol: material_manager
status: open
score: 67/70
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

## Blockers

- No `.rodata` range in `splits.txt` yet: `verify_unit.py` reports FAIL with `reloc=None/None` for the functions with literals.
- `fn_800715D4` (`GetFrameInfo`): 29 of 123 instructions differ, only registers. Retail has `frame` in `r10` and `nextFrame` in `r3`, with `mr r3,r10; mr r10,r3` at the end; ours has `r3` and `r9`, and `blend`, `next`, `flags` rotate. Tried: a separate result (28 to 45), the other order of the conversions, `x_min` (90), no `last` (29), order of the declarations. Best idea: `nextFrame` is the variable that is returned in one path.
- `LoadImageFile` (0x800736D4): 285 to our 284 instructions, 3 differ. Retail keeps the null test of the bitmap in `r30` (`mfcr`, two `mtcrf`), ours compares again. Tried: `bool` (9), `if/else`, `!bitmap ?`, the test of the registration in the function itself (3), a conditional expression for the pointer (8), a second variable (3). Best idea: the test is one value that is used three times.
- `fn_80074AB8` (`CBaseMaterial::Initialize`): 10 of 15 instructions differ, order of the stores and constants only. A search over the order gives 4; one repeated store (`blendMode = 0` again after `alpha`) gives 2; a sample of the forms with two repeated stores (one in three) does not go below 2. Best idea: `type = 1` or `flags = 2048` comes from an inline setter.

## Sources

- `enemies_world_combat_tail` uses `materials_textures_types.hpp` too: compile it after a change there.
Textures, render stages, materials and their manager.

## Attempts
- 2026-12-24 (constants): the unit owns `.rodata` 0x80260B10-0x80260C68 in `splits.txt`; every word equals retail and `verify_unit.py` gives 65/70.
  Fixed: 2 pi was wrong by one bit (`6.2831855f`), and `GetFrameInfo` sets `fraction = 1.0f` first (order of the constants). `CBaseTexture(x_bitmap*)` stands after `CUVModifier::Update`.
  The five strings from 0x80260C68 ("_diswater", "_uv_", "_uva_", "atl", "ttf") come after the constants of the late inline functions, so they are read by their labels.
  The code blocks it: `fn_800711DC` (4 of 162 instructions differ), `fn_800715D4` (29 of 123), `fn_80071D64` (3 of 154), `LoadImageFile` (3 of 285), `fn_80074AB8` (10 of 15).
