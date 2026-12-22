---
unit: game/GC_Engine
symbol: fn_800049F8 (0x800049F8-0x800063A8)
status: open
score: "code recovered; 27/30 functions equal by name with the approved flags, not promotable (function order)"
updated: 2026-12-22
levers: [constant-flag-before-if-else, matrix-store-order, late-local-initializer, dropped-function-constants, mps-float]
---

# GC_Engine

GameCube engine: start and shutdown, disc error screens, views, clip areas, page flip.

## Attempts

- 2026-12-22: split from `platform_boot_hardware_init_suite`. Each original file repeats the `x_debug.hpp` strings at the
  start of its constants, which gives the boundaries (see the session note `2026-12-22-span-10-boot-split.md`).
- 2026-12-22: read only. The source still has the old empty stubs. `fn_800049F8` draws a disc error message (five languages),
  `fn_80004CC0` is the DVD error callback given to `DVD_InitModule`, `fn_8000511C` checks reset and shuts down,
  `fn_80005B7C` is the static constructor.
- 2026-12-22: **all code recovered, unit still NonMatching.** Measured with the approved flags: 27 of 30 functions equal by name
  (`fn_8000511C`, `fn_800056FC` differ because `fn_80005EE8` and `fn_80006190` are not inlined into them, and `fn_80005B7C` only in the
  spelling of two references). `verify_unit.py` pairs functions by position and gives 3/30, because the order is wrong.
  - **What blocks promotion, 1: function order.** Retail puts every function within the automatic inline size limit, `main` included, after the
    static initializer. That is what `-finline-functions` does. `main` cannot be declared `inline`, so the pragma pair used in `GC_Font`
    cannot do it. The flag is **not approved** and is not in `configure.py`. Scratch test only: with it, all 0x19B0 bytes of .text and
    0xF8 bytes of .data are equal to the retail DOL after every relocation is resolved (test object: this source without
    `lbl_80257EF4`, and .rodata replaced by retail's, because of the next point).
  - **What blocks promotion, 2: 12 bytes of .rodata.** 1.0, 1.0, 1000.0 at 0x80257EF4 are the pool of a dropped function that was emitted after
    `fn_80006190`. A constant array always comes out before the pools of the late functions. Tried without success: `extern const`,
    `const`, `static const`, a class static, an explicit template static. The rest of .rodata is equal.
  - `GC_VRAM` was clearly not built with the flag, so it would be a per-unit choice.
  - 0x80257F00 is the start of `GC_Font`'s `x_debug.hpp` strings, which confirms the end of this unit's constants.
  - A comparison that ignores label names hid a wrong store order (`s_InTask = 0` belongs after the three unknown counters). Resolve
    the relocations before calling a function equal.
