---
unit: game/sdk_ai
symbol: fn_8014E89C
status: open
score: 19/20
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_ai

## Summary

Dolphin SDK, audio interface, 0x8014E46C - 0x8014ED48. CodeWarrior GC/1.2.5n. Split from `audio_driver_spu_hal_suite`; the ProDG code after the SDK block is now `jinxed_game_level_suite`.

## Attempts

- 2026-12-22: 19/20. Open: `fn_8014E89C` (start), 52/89 by address, all 89 instructions right. Retail reads the volume register before it writes the control register; ours keeps the volatile order, and the scheduling and registers of the block before it follow from that. If the control register is accessed as non-volatile it is 0.955 similar (only `r0`/`r5` swapped), but mixing both kinds of access is not a plausible source, so it is not in the file. Tried about 700 forms: access as array, struct, separate objects and pointers; getters and setters with and without locals; order and type of the time constants. `fn_8014EB0C` is assembly (it switches the stack).
