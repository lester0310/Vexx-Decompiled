# RingsGameAI

- **Source:** `src/game/RingsGameAI.cpp`. The file name is from the PS2 build (static variables).
- **Range:** 0x801F08D8-0x801F10D4, 17 functions; `.rodata` 0x80287AAC-0x80287B88; `.bss` 0x8031ED24-0x8031ED30
- **Status:** Matching, 17/17

## Attempts

- 2026-12-26: joined from `minigame_ai_modes` and `minigame_ai_setup`. No exception.
  - Both pieces have their constants behind the same header strings, and the static initializer at the end calls a function of the first piece.
