# sn_console_write

## Status

Complete, linked.

## Attempts

- 2026-12-24: fn_800032A0, fn_800032FC, fn_80003350 written and exact. SN library code: `write` sends files 1 and 2 to the serial console and all others to the debugger. Levers tested: `-O1`, `-O2`, `-Os`, `-mmultiple`, `-msafe-sda`, 3.9.3 and the library compiler, all with `-G8`: same result; `-G0` cannot give the `@sda21` access. Earlier approval of the same kind: `sn_heap_grow`. A port replaces the unit with its own C library.
