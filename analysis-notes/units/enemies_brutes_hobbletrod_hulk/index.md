---
unit: game/enemies_brutes_hobbletrod_hulk
symbol: enemies_brutes_hobbletrod_hulk
status: matched
score: 45/45
updated: 2026-12-24
levers: []
---

# enemies_brutes_hobbletrod_hulk

## Summary

Code of the hobbletrod, the hulk and enemies like them. Matched, 45 of 45, as seven units that own their constants: `enemies_chobbletrod`, `enemies_brute_walk`,
`enemies_chulk_modes`, `enemies_brute_update`, `enemies_brute_charge`, `enemies_brute_modes`, `enemies_brute_follow`. Shared classes: `src/game/enemies_brutes.hpp`.

## Attempts

- 2026-12-24: rewritten on `creature.hpp` with `-mps-float`; 23 to 45 of 45. What the hard functions needed:
  - `fn_801D6568`: the point goes to both targets through an inline function (`AimAt`). With the two calls written out, the address of the point stays in a register.
  - `fn_801D6710`: first the angle as a variable, then `int mode = 5; if (...) mode = 12;`.
  - `fn_801D6DD8`: the virtual functions 100 and 108 have the same return type (`int`), so their calls can share the end.
  - `fn_801D6C04`: the constant as a `const float` before the call.
