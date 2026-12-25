---
unit: game/material_manager
symbol: material_manager
status: open
score: 65/70
updated: 2026-12-24
levers: []
---

# material_manager

## Summary

Textures, render stages, materials and their manager.

## Attempts
- 2026-12-24 (constants): the unit owns `.rodata` 0x80260B10-0x80260C68 in `splits.txt`; every word equals retail and `verify_unit.py` gives 65/70.
  Fixed: 2 pi was wrong by one bit (`6.2831855f`), and `GetFrameInfo` sets `fraction = 1.0f` first (order of the constants). `CBaseTexture(x_bitmap*)` stands after `CUVModifier::Update`.
  The five strings from 0x80260C68 ("_diswater", "_uv_", "_uva_", "atl", "ttf") come after the constants of the late inline functions, so they are read by their labels.
  The code blocks it: `fn_800711DC` (4 of 162 instructions differ), `fn_800715D4` (29 of 123), `fn_80071D64` (3 of 154), `LoadImageFile` (3 of 285), `fn_80074AB8` (10 of 15).
