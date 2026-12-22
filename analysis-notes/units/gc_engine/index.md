---
unit: game/GC_Engine
symbol: fn_800049F8 (0x800049F8-0x800063A8)
status: open
score: 5/30 functions (all trivial stubs)
updated: 2026-12-22
levers: []
---

# GC_Engine

GameCube engine: start and shutdown, disc error screens, views, clip areas, page flip.

## Attempts

- 2026-12-22: split from `platform_boot_hardware_init_suite`. Each original file repeats the `x_debug.hpp` strings at the
  start of its constants, which gives the boundaries (see the session note `2026-12-22-span-10-boot-split.md`).
- 2026-12-22: read only. The source still has the old empty stubs. `fn_800049F8` draws a disc error message (five languages),
  `fn_80004CC0` is the DVD error callback given to `DVD_InitModule`, `fn_8000511C` checks reset and shuts down,
  `fn_80005B7C` is the static constructor.
