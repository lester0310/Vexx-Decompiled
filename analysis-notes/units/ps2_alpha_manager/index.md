# ps2_alpha_manager

## Status

Code and `.rodata` equal retail; linked.

## Attempts

- 2026-12-24: split out of `alpha_and_video_managers` (47 functions; before that `enemies_world_combat_tail`). Four original files: the shared header strings stand at 0x80289300 and 0x80289378, and the constants of the THP player (0x80289698) and of its drawing code (0x802896B8) start at a multiple of 8 after padding. `check.py` counts the writes to `GXWGFifo` as different; the linker resolves them.
- 2026-12-26: `SystemDraw` is a method of the real class (`ps2_alpha_manager.hpp`), 1/1, own method table (0x802D23C0).
