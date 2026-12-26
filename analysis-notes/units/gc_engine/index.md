---
unit: game/GC_Engine
symbol: fn_800049F8 (0x800049F8-0x800063A8)
status: matched
score: 30/30 functions
updated: 2026-12-22
levers: [constant-flag-before-if-else, matrix-store-order, late-local-initializer, dropped-function-constants, mps-float, finline-functions, stripped-function-stand-ins]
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
- 2026-12-22: **`-finline-functions` approved by the project owner for this unit only** and added to `configure.py`. The function order is now
  retail's. Point 1 above is closed; point 2 is still open, so the unit stays NonMatching.
  - 13 more plain forms were tried for the 12 bytes at 0x80257EF4 (template statics used from inline functions, local statics, anonymous
    namespace, dead code in the empty functions). Named data is always written before the constant pools of the late functions.
  - Scratch proof of the cause: two extra functions after `fn_8000632C` (`1.0f / x` and `1.0f / x * 1000.0f`) in a section of their own give every
    byte of .text, .rodata and .data. With that section removed from the object, the whole game links to the right SHA-1 with our object.
    Their bodies are guesses: only their constants survive in retail. **Not in the source**: it needs a decision, because it adds
    invented functions and a step to `symfix.py` (this `ngcld` crashes on `/DISCARD/`).
  - `verify_unit.py` gives 20/30 for that object. The other ten differ only in names: it compares pointers in .data by symbol name, so retail's
    `lbl_80257160` and our `.rodata+8` count as different although they are the same place, and all .data references then fail.
- 2026-12-22: **matched, 30/30, and promoted.** The project owner approved the stand-ins for this unit, with a comment in the source.
  - `GC_Engine_StandIn1` and `GC_Engine_StandIn2` put 1.0, 1.0 and 1000.0 at 0x80257EF4. They are **not recovered code**. `symfix.py` removes
    their section `.stripped`, and stops the build if other code uses it. Without `MATCHING_BUILD` (a port) they do not exist.
  - `verify_unit.py` now resolves a pointer into a section that is already proven equal, so `lbl_80257160` and `.rodata+8` are the same
    place. Pointers into any other section must still match by name. Checked on all 2,052 matched units: 2,050 pass.
    `libm_sinf` (data only) and `fn_8018d5ec` (one reference that dtk left as a number) also fail with the old version.
  - dtk left four references in `fn_80005B7C` as plain numbers; they are now in `add_relocations` in `config.yml`.
- 2026-12-22: recheck: without `-finline-functions` `.text` is 0x1854 instead of 0x19B0 bytes. Both exceptions stay.
- 2026-12-26: the file owns more of its data: .rodata 0x80257110-0x80257F00 (was 0x80257158-0x80257F00). `verify_unit.py` -> 30/30 functions, `main.dol` identical.
