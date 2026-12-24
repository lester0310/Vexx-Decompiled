---
unit: game/enemies_cghost
symbol: enemies_cghost
status: open
score: 27/28
updated: 2026-12-24
levers: []
---

# enemies_cghost

## Summary

Not ghost code: the modes that all creatures have. One function starts a mode, the next one runs it every frame. Shared helpers: `src/game/enemies_creature_base.hpp`.

## Attempts

- 2026-12-24: rewritten on `creature.hpp` with `-mps-float`; 1 to 27 of 28.
- 2026-12-24: joined with `enemies_creature_touch` and `enemies_creature_contact` (one original file: a `double` needs `.rodata` from 0x80284020), then cut at the
  8-aligned addresses into `enemies_creature_contact` (10 functions, matched), `enemies_creature_free_way` (open) and `enemies_creature_base_modes` (20 functions, matched).
  What the hard functions needed:
  - `fn_801C9754`: the last two stores after a hit are in an inline function, value first (`MarkHurt`).
  - `fn_801C9C04`: a vector that an inline function returns (`CopyOf`) is addressed directly on the stack; the fields are then set one by one.
  - `fn_801C9D88`: an unused `Vec3` after `home` (frame 16 bytes larger in retail). See AGENTS.md. Tried without it: three forms of an inline function that returns
    the vector, a temporary for the call, copies of the parameters, the angles through an inline function (22 to 53 instructions away).
  - `fn_801CA94C`, `fn_801CC0F8`: virtual slots 101 **and** 102 return `int`. With only 102, `fn_801DE1EC` in the looker breaks.
  - `fn_801CAC00`: a named reference to `self->push` before `+=`.
  - `fn_801CB4E0`: the target is read with a conditional expression in the function itself. Through the inline `Prey(self)`, the two null tests see different registers.
  - `fn_801CC2F4`: returns the matrix.
- 2026-12-24: open, `fn_801CA1F4` (301 instructions, same length, 34 differ in registers only). Retail keeps the address of `ways[0].blocked` in a register from before the
  loop of the constructor and stores all three flags through it (0, 16, 32). Best forms: `int* blocked = &ways[0].blocked` with `blocked[4]`, `blocked[8]` (14: only the
  first store is direct), and the same pointer set before an explicit clearing loop on a struct without constructor (11: all stores right, but the last loop does
  not make its own copy `mr r7,r26`). Tried without effect: references per direction, an inline function per direction, seven forms of the normalisation, the last
  loop as an inline function.
