---
unit: game/enemies_cghost
symbol: enemies_cghost
status: open
score: 19/28
updated: 2026-12-24
levers: []
---

# enemies_cghost

## Summary

Not ghost code: the modes that all creatures have. One function starts a mode, the next one runs it every frame. Shared helpers: `src/game/enemies_creature_base.hpp`.

## Attempts

- 2026-12-24: rewritten on `creature.hpp` with `-mps-float` (not yet set in `configure.py`); 1 to 19 of 28. Open:
  - `fn_801C9754` (191): takes damage. 191/191, only the registers of the last block differ (f0/f13).
  - `fn_801C9C04` (99 for 97): retail reads `from` and `way` directly from the stack, ours through a base register.
  - `fn_801C9D88` (90/90, only the frame is 16 bytes smaller): an unused `Vec3` makes it exact, but it is not known what stood there.
  - `fn_801CA1F4` (301): retail stores the `blocked` flags through a pointer to the first one. An own array index, a pointer to the structs and an inline
    function for one direction do not give this.
  - `fn_801CAC00` (168 for 167): the length of the vector is set through a second pointer. Best form so far: a function that returns the vector (37 away).
  - `fn_801CB4E0` (133 for 132): retail tests the prey once and keeps the result in cr6. `bool`, `int`, `const` and inline forms do not give this.
  - `fn_801CC2F4` (105 for 106): one copy of the matrix pointer is missing.
  - `fn_801CA94C`, `fn_801CC0F8`: both are exact when virtual slot 102 returns `int`, but then `fn_801DE1EC` in `enemies_looker_head` is not (416 for 428
    bytes): the compiler joins the call with `V76(15)`. The slot stays `void` in `creature.hpp` until a form is found that fits all three.
