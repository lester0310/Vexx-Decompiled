---
unit: game/sn_runtime_helpers
symbol: fn_800048A0 (0x800048A0-0x80004904)
status: matched
score: 8/8 functions
updated: 2026-12-22
levers: []
---

# sn_runtime_helpers

Library code from SN Systems (libsn), not game code. It is three pieces, built in three ways.

## Attempts

- 2026-12-22: split from `platform_boot_hardware_init_suite`. Each original file repeats the `x_debug.hpp` strings at the
  start of its constants, which gives the boundaries (see the session note `2026-12-22-span-10-boot-split.md`).
- 2026-12-22: read only. `fn_80004830` allocates from the OS arena or heap, `fn_800048A0` looks like `__fixunsdfsi`,
  0x800048E8-0x80004900 are single jumps into the 64-bit division helpers, `fn_80004904` looks like `__va_arg`.
- `fn_80004830` reads `__OSCurrHeap` with an `@sda21` relocation, so it was not built with `-G0`. See
  `sessions/2026-12-22-older-library-compiler.md`: this may be the same prebuilt library code. Not tested.
- 2026-12-22: **identified, and the source is recovered.** The unit stays NonMatching, because each piece needs a setting that is not approved.
  | Piece | What it is | Result |
  |---|---|---|
  | `fn_80004830` | C, heap growth (arena, then `OSAllocFromHeap`) | Exact (112 bytes, 5 relocations) with stock 3.9.3 and `-G8`. With `-G0`, `__OSCurrHeap` is read by address, not `@sda21` |
  | 0x800048A0-0x80004904 | Assembly: `__cvt_fp2unsigned`, `__shr2u`, `__div2i`, `__shl2i`, `__mod2i`, `__shr2i`, `__div2u`, `__mod2u` | Not possible from C, see below |
  | `fn_80004904` | C, `__va_arg` for CodeWarrior's argument lists | Exact (244 bytes, no relocations) with CodeWarrior 1.2.5n and the project's `cflags_sdk` options |
  - Both C results come from the committed source file, compiled in scratch. A full link of the split pieces was **not** tried.
  - Why the middle piece is assembly: a bare `b` to another function never comes from these compilers (3.9.3 makes a frame, `bl` and `blr` even
    for a plain forwarding call). `__cvt_fp2unsigned` is SN compiler output except `lis`/`addi`/`lfd`, where ProDG 3.5, 3.5b140, 3.7, 3.8.1,
    3.9.3 and the library compiler all fold the address into the `lfd`. The RE4 project found the same code in SN's `libsn.a` as
    `tealeaf.o`, assembled from a preprocessed assembly file. Used as evidence only; nothing was copied.
  - The callers agree: nearly all are CodeWarrior-built SDK units, which use CodeWarrior's names for these functions.
  - Its only constant is the double 2^31 at 0x80257108 (8 bytes). The strings after it belong to another file.
  - To promote: split into three units, approve `-G8` for the first, CodeWarrior for the third, and eight assembly functions for the second.
  - The earlier guesses (`__fixunsdfsi`, SN library compiler) were wrong: the library compiler is not needed.
- 2026-12-22: **matched and promoted, all 10 functions.** The project owner approved the split, `-G8`, CodeWarrior and the eight assembly functions.
  The unit is now three: `sn_heap_grow` (1/1), `sn_runtime_helpers` (8/8, 25 asm instructions) and `sn_va_arg` (1/1). The full link gives the
  right SHA-1. `lbl_80257108` was split in `symbols.txt`: the double (8 bytes) is this unit's, the two strings after it are not.
