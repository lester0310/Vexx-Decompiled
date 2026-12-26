---
unit: game/level_entry_tasks
symbol: fn_801582EC
status: matched
score: 7/7 functions
updated: 2026-12-22
levers: []
---

# level_entry_tasks

## Summary

CLevelEntryTask, CLevelEntryTasks. ProDG game code.

## Attempts

- 2026-12-22: Split from `jinxed_game_level_suite` along the PS2 class names.
- 2026-12-22: 7/7, promoted. The vector members are declared out-of-line class members and mapped in `tools/sym_fixups.json`; inline wrappers change the register allocation.

## Blockers

- None recorded.

## Sources

- [older library compiler](../../sessions/2026-12-22-older-library-compiler.md)

The source file was `level_entry_tasks.cpp` until 2026-12-26; it is `LevelEntryTasks.cpp` now.
