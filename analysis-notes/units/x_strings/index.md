---
unit: game/x_strings
symbol: x_strings
status: open
score: 21/22
updated: 2026-12-22
levers: []
---

# x_strings

## Summary

Debugger link over EXI (0x80016A84-0x80017560), CodeWarrior GC/1.2.5n. The unit keeps its old name. Only `fn_80016A8C` (send a packet) is open.

## Attempts

- 2026-12-22: 21/22. `fn_80016A8C` is 100/152: the instructions and their order are right, only register numbers and stack slots differ. Retail keeps the constant 0x40000000 in r31 in the first two status loops (ours r24 and r26) and in r27 in the last one (ours r28). Retail stack slots: status 0x54, commands 0x50, 0x4C, 0x44 and 0x3C, so there is one more word next to each of the last two. About 3,100 generated forms were compared by these slots and registers: declaration order, nested and flat helpers, return forms, wrappers for the wait loops, the command as a parameter or as a local. A local for the command in the caller gives the right status slot (106/152). None puts the constant in r31.
