---
unit: game/Level
symbol: Level
status: matched
score: 172/172
updated: 2026-12-26
levers: []
---

# Level

## Summary

`Level.cpp` of the original (0x80046F80-0x80052670). It was three units before: [scene_level_management_suite](../scene_level_management_suite/index.md), `level_tail` and `level_inline_functions`. Their notes stay where they are.

## Attempts

- 2026-12-26: joined; 172/172 functions, all sections equal, `main.dol` identical, 17,764 bytes of data. `_GLOBAL_.I` at the end calls `__sinit` at 0x80050530, and the constants of the three parts interleave: that proves one file.
- 2026-12-26: request for two exceptions, approved by the project owner, who wants Fable to check again whether they are necessary:
  - `unused[880]` in `CLevel_Render`: without it 19 of 194 differ (stack offsets only); 876 to 880 bytes give 0, 872 and 881 give 19. Two `View` objects in a block that never runs also give 0. 51 other forms measured.
  - `actor = 0;` in `UpdateRegularActors` after the early insertion: without it 1008 bytes instead of 1004. About 20 other forms gave 1 to 70 different.
