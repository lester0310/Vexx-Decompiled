---
unit: game/enemies_path_navigation
symbol: enemies_path_navigation
status: matched
score: 36/36
updated: 2026-12-24
levers: []
---

# enemies_path_navigation

## Summary

Code of enemies that throw projectiles, attack when they face the player, or fly along a curve. Matched, 36 of 36, as six units that own their constants:
`enemies_projectile_throw`, `enemies_facing_attack`, `enemies_straight_projectile`, `enemies_projectile_step`, `enemies_facing_modes`, `enemies_flying_modes`.
Shared classes: `src/game/enemies_projectile_enemies.hpp`.

## Attempts

- 2026-12-24: rewritten on `creature.hpp` with `-mps-float`; 19 to 36 of 36. What the hard functions needed:
  - `fn_801CFB68`: `fn_800BA00C` returns an `int` (a solution was found) and writes the velocity through a pointer. As a function that returns a `Vec3`, or as
    a `void` function, two instructions before the call change places (25 forms tested).
  - `fn_801CFCC0`: the limit 5.0 as a `const float` in an inner block, so `lis` comes before the call of `Player`.
  - `fn_801D0400`: both branches return the result of the mode change.
  - `fn_801D0618`: 0.15 as a `const float` in the `else` block, for the order of the constants; the test for a missing mode returns `int`, not `bool`.
  - `fn_801D0D08`, `fn_801D1068`: the contact test is written out in the condition. An inline function that returns `bool` leaves a second test.
