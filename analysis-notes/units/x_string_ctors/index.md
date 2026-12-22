---
unit: game/x_string_ctors
symbol: x_string_ctors
status: matched
score: 8/8
updated: 2026-12-21
levers: []
---

# x_string_ctors

## Summary

The non-member half of the string class: substr, compare, truncate, left, right, printf and the two operator+ functions.

## Attempts

- 2026-12-21: Rewrote the unit around one string class with inline constructors. Levers: read the length through a header pointer local (moves the temp store of the by-value argument after the load); the search pointer is set between the null test and the empty test; Erase copies its length in both arms of the npos test. .rodata 0x80258DD0-0x80258DD4 is the empty string literal. Result: matched, 8/8.
