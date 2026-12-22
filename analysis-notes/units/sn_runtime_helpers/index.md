---
unit: game/sn_runtime_helpers
symbol: fn_80004830 (0x80004830-0x800049F8)
status: open
score: 0/10 functions
updated: 2026-12-22
levers: []
---

# sn_runtime_helpers

SN startup and compiler helpers, not game code.

## Attempts

- 2026-12-22: split from `platform_boot_hardware_init_suite`. Each original file repeats the `x_debug.hpp` strings at the
  start of its constants, which gives the boundaries (see the session note `2026-12-22-span-10-boot-split.md`).
- 2026-12-22: read only. `fn_80004830` allocates from the OS arena or heap, `fn_800048A0` looks like `__fixunsdfsi`,
  0x800048E8-0x80004900 are single jumps into the 64-bit division helpers, `fn_80004904` looks like `__va_arg`.
- `fn_80004830` reads `__OSCurrHeap` with an `@sda21` relocation, so it was not built with `-G0`. See
  `sessions/2026-12-22-older-library-compiler.md`: this may be the same prebuilt library code. Not tested.
