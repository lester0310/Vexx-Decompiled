---
unit: game/fn_8022b8e0
symbol: fn_8022b8e0
status: matched
score: 1/1
updated: 2026-12-21
levers: []
---

# fn_8022b8e0

## Summary

Colour bytes to a vector, returned by value.

## Attempts

- 2026-12-21: Code is byte exact, but the unit stays NonMatching. Its constants at 0x8025C6A8 come from an earlier file while its text sits with the shared inline copies, so giving it that .rodata makes a circular link order and the build stops. A first promotion attempt hid that failure behind an old main.dol. Result: matched, 1/1.
