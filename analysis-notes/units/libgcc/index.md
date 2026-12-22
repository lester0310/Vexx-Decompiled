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
- 2026-12-22: libgcc's exception code at 0x80153F40-0x8015402C is now `crt_exception`: exact with the stock compiler and normal flags.
