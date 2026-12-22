---
unit: game/libgcc_*
symbol: fn_8003E2D0 (0x8003E2D0-0x8003F964)
status: matched
score: 10/10 functions
updated: 2026-12-22
levers: [library-compiler]
---

# SN libgcc units

One page for all `libgcc_*` units: `libgcc2.c` of GCC 2.95.3 as SN published it, built with the library compiler and
`cflags_libgcc`. Each of the four division units has its own copy of the bit-length table, as in retail.

## Attempts

- 2026-12-22: all 10 functions exact: constructors and `__main`, the three 64-bit shifts, the four divisions, `__floatdidf`.
- Lead: libgcc's exception code is at 0x80153F60-0x8015402C, inside `jinxed_game_level_suite`. It matches with `-G8`
  and the stock compiler. Not split; `-G8` needs the project owner's approval.
