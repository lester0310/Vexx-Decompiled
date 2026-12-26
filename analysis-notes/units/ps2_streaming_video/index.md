# ps2_streaming_video

## Status

Code and `.rodata` equal retail; linked.

## Attempts

- 2026-12-24: split out of `alpha_and_video_managers` (47 functions; before that `enemies_world_combat_tail`). Four original files: the shared header strings stand at 0x80289300 and 0x80289378, and the constants of the THP player (0x80289698) and of its drawing code (0x802896B8) start at a multiple of 8 after padding. `check.py` counts the writes to `GXWGFifo` as different; the linker resolves them.
- 2026-12-26: The file owns its early variables (0x802A7FA0-0x802A7FD8). Its tables (or those of its neighbours) sit in table units, because the link order has all early data before the tables. `verify_unit.py --all`: 21 of 21 functions exact.
