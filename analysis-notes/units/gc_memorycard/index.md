---
unit: game/GC_MemoryCard
symbol: MC_PRINT__FUcPce (0x800084BC-0x80009F5C)
status: open
score: 0/15 functions
updated: 2026-12-22
levers: []
---

# GC_MemoryCard

Memory card manager (`PS2MemoryUnitManager` in the PS2 version).

## Attempts

- 2026-12-22: split from `platform_boot_hardware_init_suite`. Each original file repeats the `x_debug.hpp` strings at the
  start of its constants, which gives the boundaries (see the session note `2026-12-22-span-10-boot-split.md`).
- 2026-12-22: not read yet. The source still has the old empty stubs.
