---
unit: game/mascot_saved_game
symbol: fn_80158588
status: matched
score: 22/22 functions
updated: 2026-12-22
levers: []
---

# mascot_saved_game

## Summary

CMascotSavedGame. ProDG game code.

## Attempts

- 2026-12-22: Split from `jinxed_game_level_suite` along the PS2 class names.
- 2026-12-22: 22/22, promoted. `bool exist = true; if (!histories) exist = false;` in an inline member gives the retail `li 1 / cmpwi / li 0` test (a `? true : false` folds). The stream is an array of 512 words, not a struct with an `items` member. `CJinxedGame* game = _g_JinxedGame; game->playTime = f();` loads the pointer before the call. Constants are `extern const`: the unit does not own its `.rodata`.

## Blockers

- None recorded.

## Sources

- [older library compiler](../../sessions/2026-12-22-older-library-compiler.md)

The source file was `mascot_saved_game.cpp` until 2026-12-26; it is `MascotSavedGame.cpp` now.
