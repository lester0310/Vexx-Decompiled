---
unit: game/crt_malloc
symbol: fn_80152B44
status: matched
score: 9/9 functions
updated: 2026-12-22
levers: []
---

# crt_malloc

## Summary

newlib `atexit`, `sbrk` and the malloc family (Doug Lea malloc 2.6.4), 0x80152B44 - 0x80153704. Stock compiler, normal flags.

## Attempts

- 2026-12-22: 9/9. The bin table `lbl_802A74A8` is one object of 0x408 bytes: the splitter had cut it into 129 symbols, now merged. In C++, write `(x & PREV_INUSE) == 0`: `!(x & 1)` adds an `xori`. `.sdata` addressing comes from section attributes.

## Blockers

- None recorded.

## Sources

- [older library compiler](../../sessions/2026-12-22-older-library-compiler.md)
