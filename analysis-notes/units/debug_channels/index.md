# debug_channels

## Status

Complete, linked.

## Attempts

- 2026-12-24: fn_800B17C8, fn_800B17CC written and exact. The seven names and their order are the 1-byte objects of `DebugI.cpp` in the PS2 symbol table (0x3D1238-0x3D1250). The GameCube game uses 0x80309C00, 01, 09, 0C, 16 and 17 in the same order; the objects between them are never used. 25 to 32 objects fit (the next file starts at 0x80309C20).
