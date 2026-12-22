---
unit: game/enemies_cyabuguarddog
symbol: enemies_cyabuguarddog
status: matched
score: 29/29
updated: 2026-12-21
levers: []
---

# enemies_cyabuguarddog

## Summary

Shared creature mode functions: chaser list, reach test, property parsing, mode choice.

## Attempts

- 2026-12-21: Wrote all 29 functions on `creature.hpp` and gave the unit its .rodata (0x802842F0-0x802842FC). `lhz` of a 32-bit flag word comes from a `bool` accessor around the bitfield; a named `const float reach` puts 20.0f before 0.0f in the literal pool. Hash OK. Result: matched, 29/29.
