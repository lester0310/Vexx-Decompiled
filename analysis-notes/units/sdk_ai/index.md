---
unit: game/sdk_ai
symbol: fn_8014E89C
status: matched
score: 20/20
updated: 2026-12-22
levers: [codewarrior-sdk, volatile-statement-order]
---

# sdk_ai

## Summary

Dolphin SDK, audio interface, 0x8014E46C - 0x8014ED48. CodeWarrior GC/1.2.5n. Split from `audio_driver_spu_hal_suite`; the ProDG code after the SDK block is now `jinxed_game_level_suite`.

## Attempts

- 2026-12-22: 19/20. Open: `fn_8014E89C` (start), 52/89 by address, all 89 instructions right. Retail reads the volume register before it writes the control register; ours keeps the volatile order, and the scheduling and registers of the block before it follow from that. If the control register is accessed as non-volatile it is 0.955 similar (only `r0`/`r5` swapped), but mixing both kinds of access is not a plausible source, so it is not in the file. Tried about 700 forms: access as array, struct, separate objects and pointers; getters and setters with and without locals; order and type of the time constants. `fn_8014EB0C` is assembly (it switches the stack).
- 2026-12-22: `fn_8014E89C` again, no progress (52/89). All 20 CodeWarrior versions in `build/compilers/GC` tried in scratch: 1.2.5n is the closest, 1.0, 1.1 and 1.2.5 are almost equal, 1.3 and later are far off, so the version is right. Reading both registers into locals first, bit-fields, a comma expression and calls of `fn_8014E870`/`fn_8014E844` are not better than the current source. Do not retry without a new idea about why the volume register is read before the control register is written.
- 2026-12-22: **matched, 20/20, and promoted** (DOL SHA-1 OK). `fn_8014E89C` sets both volumes first and resets the sample counter in the control register after that. CodeWarrior moves the control access in front of the volume writes, although both are `volatile`, so the disassembly shows the opposite order. The two entries above assumed the disassembly's order. Found by reading the volume register into a local before the control write: that gave retail's order and registers for the block and left only `r30`/`r31` swapped.
