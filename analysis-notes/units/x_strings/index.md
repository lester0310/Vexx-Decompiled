---
unit: game/x_strings
symbol: x_strings
status: matched
score: 22/22
updated: 2026-12-22
levers: []
---

# x_strings

## Summary

Debugger link over EXI (0x80016A84-0x80017560), CodeWarrior GC/1.2.5n. The unit keeps its old name. All functions match.

## Attempts

- 2026-12-22: 21/22. `fn_80016A8C` is 100/152: the instructions and their order are right, only register numbers and stack slots differ. Retail keeps the constant 0x40000000 in r31 in the first two status loops (ours r24 and r26) and in r27 in the last one (ours r28). Retail stack slots: status 0x54, commands 0x50, 0x4C, 0x44 and 0x3C, so there is one more word next to each of the last two. About 3,100 generated forms were compared by these slots and registers: declaration order, nested and flat helpers, return forms, wrappers for the wait loops, the command as a parameter or as a local. A local for the command in the caller gives the right status slot (106/152). None puts the constant in r31.
- 2026-12-22: still 21/22. Best form now has 44 different words of 152 (was 52): in `WriteMail`, put the masked word in a local before `Select(4)`, then store it in `command`. Stack slots are then right except the last command (0x40, retail 0x3C). The registers did not move: in all 2,313 forms that compiled to a comparable function, the constant 0x40000000 was in r24, r26, r28 (retail r31, r31, r27), with the command as a literal, a parameter, a caller variable or a constant. Compiler and options are right: only 1.2.5n with `-O4,p` gives the other 21 functions. C and C++ mode give the same code. In retail r31 is also taken during the last loop, so the constant of the first two loops behaves like a variable that stays alive to the end.
- 2026-12-22: **22/22.** Each helper (`Select`, `Wait`, `Deselect`) returns success, and each caller adds the result of `Wait` and `Deselect` to `failed`. That fixed all registers of `fn_80016A8C`, and only this style, used the same way in all callers, matches the six functions that use the helpers. The last difference was the stack: retail has one unused word on each side of the mail command, so `WriteMail` has two more named locals. Their names and exact split (`payload`, `header`) are inferred: several equivalent splits give the same code.
