---
unit: game/fn_801bb498
symbol: fn_801BB498
status: matched
score: 226/226
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, real-class-layout]
---

# fn_801BB498

## Attempts

- 2026-12-21: matched 226/226. Boss pursuit update, same class family as `fn_801bb0e4`.
  - `if (over || near) { if (!over) {...} call } else far`: the repeated test is threaded
    away and gives retail's shared call.
  - The word test `& 0xFF00FF00` is two merged byte flags (1428 and 1430).
  - The squared leash is assigned before its guard is set.
  - `-mps-float`, literals, own `.rodata` `0x80282A88..0x80282A9C`.

## Blockers

- None (resolved 2026-12-21).
