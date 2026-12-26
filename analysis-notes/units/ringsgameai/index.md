# RingsGameAI

- **Source:** `src/game/RingsGameAI.cpp`. The file name is from the PS2 build (static variables).
- **Range:** 0x801F08D8-0x801F10D4, 17 functions; `.rodata` 0x80287AAC-0x80287B88; `.bss` 0x8031ED24-0x8031ED30
- **Status:** Matching, 17/17

## Attempts

- 2026-12-26: joined from `minigame_ai_modes` and `minigame_ai_setup`. No exception.
  - Both pieces have their constants behind the same header strings, and the static initializer at the end calls a function of the first piece.
- 2026-12-26: on real classes (`minigame_ai_class.hpp`), 17/17, and the file makes its three method tables (0x802D1230-0x802D15E8).
  - The names were wrong: the tables and seven functions had the name of a template of the other mini game. The constructor that stores 0x802D12C0 is the one of `CRingsGameAI`, and its `Setup` adds the states as in the PS2 build.
  - The three copies of `CTakeAwayUserControlAI` (0x80252AEC-0x80253248) had each other's names too. Read: 0x802B6CC0 keeps the old opponent of the player (`NoControlWhileFallingBehavior`, `RestorePlayerControl`),
    0x802B6500 waits for a flag of the referee (`WaitForRoundStartBehavior`), and 0x802B61D8 is a third copy that the PS2 build does not have (INFERRED: `WaitForRespawnBehavior`).
