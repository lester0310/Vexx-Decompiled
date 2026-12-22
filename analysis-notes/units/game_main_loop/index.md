---
unit: game/game_main_loop
symbol: QuagMain__FiPPc .. 0x8004448C (126 functions)
status: open
score: 126/126 functions byte-exact
updated: 2026-12-21
levers: [mps-float, split]
---

# game_main_loop

## Attempts

- 2026-12-21: split from `platform_game_main_loop_suite` at `QuagMain` (0x8003FAC8), because this half is built with
  `-mps-float` and the runtime half is not. 126/126 with both fake stack pads removed. Not promoted yet: the source
  still has `volatile` casts on ordinary data and a one-pass `do { } while (false)`, which are fake code. History
  before the split: [platform_game_main_loop_suite](../platform_game_main_loop_suite/index.md).
