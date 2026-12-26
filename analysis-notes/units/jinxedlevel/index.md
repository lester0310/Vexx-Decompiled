---
unit: game/jinxed_level
symbol: fn_80156E84
status: matched
score: 18/18 functions
updated: 2026-12-22
levers: []
---

# jinxed_level

## Summary

CJinxedLevel. ProDG game code.

## Attempts

- 2026-12-22: Split from `jinxed_game_level_suite` along the PS2 class names.
- 18/18, promoted with its own `.rodata` (0x80273748-0x802739F8) and `.data` lists (0x802A7910-0x802A796C). `-mps-float` explains the 8 extra frame bytes of `fn_801576BC` and `char path[256]` in `Setup`. `Setup` needed: `const float scale = 16.0f` before the clock call (keeps the `lis` before `x_rand2`), `const bool world` and `const bool popup = !world && x_strstr(...)` (keeps the second `cmpwi` of `world`), a color class with `Set(const RgbaColor&)`, `(rgba << 24) >> 24` for the channels, and `fn_80051B6C` declared as returning `int`. The two floats of SetupClock's stripped own copy are plain named data. The virtual table stays in the retail data (`#pragma interface`).
- 2026-12-26: the file owns more of its data: .bss 0x8031D00C-0x8031D010. `verify_unit.py` -> 18/18 functions, `main.dol` identical.
- 2026-12-26: One cast, because CJinxedGame is a real class now. `verify_unit.py --all`: 18 of 18 functions exact.

## Blockers

- None recorded.

## Sources

- [older library compiler](../../sessions/2026-12-22-older-library-compiler.md)

The source file was `jinxed_level.cpp` until 2026-12-26; it is `JinxedLevel.cpp` now.
