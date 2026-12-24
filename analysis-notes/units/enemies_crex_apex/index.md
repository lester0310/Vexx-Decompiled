---
unit: game/enemies_crex_apex
symbol: enemies_crex_apex
status: matched
score: 80/80
updated: 2026-12-24
levers: []
---

# enemies_crex_apex

## Summary

Code of the Rex, an enemy that jumps on the player from a distance, and its two variants. Matched, 80 of 80, as seven units that own their constants:
`enemies_watcher_update`, `enemies_rex_jump`, `enemies_rex_search`, `enemies_rex_attack`, `enemies_rex_modes`, `enemies_rex_waiting`, `enemies_rex_hidden`.
Shared classes: `src/game/enemies_rex.hpp`. No exceptions.

## Attempts

- 2026-12-24: rewritten on `creature.hpp` with `-mps-float`; 50 to 80 of 80. What the hard functions needed:
  - `fn_801DA548`: the cosine is a `static const float`, not a `static float`.
  - `fn_801DA76C`: the target is a local pointer that is read once.
  - `fn_801DA93C`: the step helper takes the target as a value (`StepTo`).
  - `fn_801DACB4`: the mode changes go through `ChangeMode()`, which keeps the result in a local. This also removed the exception in `enemies_flink_modes`.
  - `fn_801DB2D4`: the view direction is read through a `const Vec3&`.
  - `fn_801DB47C`: the constructor is written out; the two variants use the same code as an inline function (`ConstructRex`).
  - Constants at 0x8028593C-0x80285944 and 0x80285954-0x8028595C belong to constructors that the original linker stripped. They stay outside the units.
