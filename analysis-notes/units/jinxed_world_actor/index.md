---
unit: game/jinxed_world_actor
symbol: fn_801591C4
status: matched
score: 7/7 functions
updated: 2026-12-22
levers: []
---

# jinxed_world_actor

## Summary

world actor creation. ProDG game code.

## Attempts

- 2026-12-22: Split from `jinxed_game_level_suite` along the PS2 class names.
- 7/7, promoted. The calls that add an actor are declared as returning `int`, the call that removes one as `void`. Constants are `extern const`: the unit does not own its `.rodata`.

## Blockers

- None recorded.

## Sources

- [older library compiler](../../sessions/2026-12-22-older-library-compiler.md)
