---
unit: game/enemies_world_creatures_predators
symbol: enemies_world_creatures_predators
status: matched
score: 82/82
updated: 2026-12-24
levers: []
---

# enemies_world_creatures_predators

## Summary

Code of two enemies that lunge at the player and of a third that follows the navigation graph, turns its head to the player and reacts to
messages of the level. Shared classes: `src/game/enemies_predators.hpp`. The names are INFERRED. Only `fn_801D80F0` is open.
The unit still has to be split to own its constants. The count ignores constant ownership; `verify_unit.py` was not run.

## Attempts

- 2026-12-24: rewritten on `creature.hpp` with `-mps-float`; 49 to 81 of 82. What the hard functions needed:
  - `fn_801D883C`: the bone callback of the looker (`fn_801DD6F4`), but with RotateZ(yaw) before and PreRotateY(pitch) after.
  - `fn_801D97F8`: the choice of the next node is an inline function that returns from inside its endless loop (loop.c then moves the first
    return out of the loop). The link numbers go in as a struct by reference, and one end of the link is read through an inline function.
  - `fn_801DA154`: the bone list needs an `operator[]` with an unsigned index, as in the game's vector class (`lwzx base,index`).
  - `fn_801D96C4`: `fn_800756FC` returns a value. `fn_801D9224`: the comparison is written once for each sign.
  - `fn_801D82E0`, `fn_801D8648`: found by trying all orders of the stores to the flags.
- 2026-12-24: open, `fn_801D80F0` (constructor, 124 instructions, same length). Only the order of the constant loads and stores to the mouth point and the
  three angle sets (1480-1524) differs: retail makes the addresses of all four limits before the first store. Tried: `Set`, `Zero`, placement
  construction, assignment of temporaries (adds stack copies), the limits as named locals and as parameters of an inline function, and
  300 orders of the first six statements. The best orders differ less, but would create the constants in the wrong order.
- 2026-12-24 (integration): split by constant runs into `enemies_predator_types`, `_path_start`, `_path`, `_update`, `_modes`, `_path_choice` (81 functions, all
  gates passed, `main.dol` SHA-1 OK) and `enemies_predator_create` (open: the constructor `fn_801D80F0`; its last two rounds, an inline `Construct...` function
  and 400 orders of the single fields, gave nothing better than 21). In `fn_801D7A58`, `const float longest = 5.0f;` before the test puts 5.0 before the 0.0 of
  `ModeTime()`; `cmpsub.py` does not see this, only the image check does.
- 2026-12-24: **82 of 82, all units matched.** `fn_801D80F0`: the three `Set` calls of the look angles are in an inline function of their own (`SetLookLimits(Look&)`),
  the mouth point stays outside it.
