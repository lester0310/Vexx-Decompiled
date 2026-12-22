---
unit: game/crt_exception
symbol: fn_80153F40
status: matched
score: 5/5 functions
updated: 2026-12-22
levers: []
---

# crt_exception

## Summary

libgcc `__pure_virtual` and the kept part of the exception context code, 0x80153F40 - 0x8015402C. Stock compiler, normal flags, C unit.

## Attempts

- 2026-12-22: 5/5. `memset` must be the compiler's built-in (it adds `crclr` and keeps the address in `r30`), and only the C front end has it, so this is a `.c` unit. The name is mapped in `tools/sym_fixups.json`. No `-G8` is needed: section attributes give the small-data addressing.

## Blockers

- None recorded.

## Sources

- [older library compiler](../../sessions/2026-12-22-older-library-compiler.md)
