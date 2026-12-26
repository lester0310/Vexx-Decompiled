---
unit: game/x_std
symbol: x_std
status: matched
updated: 2026-12-26
levers: []
---

# x_std

## Summary

Data only: two strings of `x_debug.hpp` (0x80258D64-0x80258D98) and the two pointers to the functions that `x_std` allocates with (0x8029CB58-0x8029CB60). The file name is INFERRED.

## Attempts

- 2026-12-26: split off from `x_std_string`. Proof of a file of its own: retail has two copies of the strings, and one file has only one. `main.dol` OK.
