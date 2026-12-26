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
- 2026-12-26 (work/fable, the second check that the owner asked for): **both are still necessary; no ordinary form found.** 172/172 with both, measured again: without the array `CLevel::Render` 19 of 194, without `actor = 0;`
  `UpdateRegularActors` 1 of 251.
  - `unused[880]`, new forms (all 19 of 194, the frame does not grow): an inline function with a `View` local in a branch that its constant argument makes dead (`inline void DebugView(CCamera* c) { if (c) { View v; ... } }`),
    called with 0 twice in the `else` branch, once there, and twice at the top. So an inline expansion whose body is dead reserves nothing; only two objects declared in the function itself, in one block, give the 880 bytes.
    Retail calls `BeginRender` and `EndRender` in all places (they are defined later), so neither can be the source of the two views. The PS2 function has a 64-byte frame. What the 880 bytes were stays unknown.
  - `actor = 0;`, new forms after the early insertion: `for (int k = 0; k < 0; ++k) { }` 2, a switched-off block with a loop 2, `do { } while (0);` 7, a test whose body is dead (`int a = actor->timeKind; if (a) a = a + 1;`) 92.
    The statement must be a store to a variable that the function reads elsewhere (a store to a new variable is deleted before gcse and changes nothing), and it must stand after the first early insertion only. The PS2
    function has `InsertByUpdateOrder` as a real function in both branches and shows no statement after it.
