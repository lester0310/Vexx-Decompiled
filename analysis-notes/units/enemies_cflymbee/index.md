---
unit: game/enemies_cflymbee
symbol: enemies_cflymbee
status: matched
score: 89/89
updated: 2026-12-24
levers: []
---

# enemies_cflymbee

## Summary

Code of a jumping enemy, the flymbee, and the enemy that carries the player to its drop point. Matched, 89 of 89, as six units that own their constants:
`enemies_jumper_attack`, `enemies_jumper_modes`, `enemies_cflymbee_approach`, `enemies_carrier_flight`, `enemies_cflymbee_modes`, `enemies_player_angle`.
Shared classes: `src/game/enemies_flymbee.hpp`.

## Attempts

- 2026-12-24: rewritten on `creature.hpp` with `-mps-float`; 60 to 89 of 89. What the hard functions needed:
  - `fn_801D259C`: the last step (`EaseSpeed`) stands in both branches of the test before it. Retail has its first instructions twice and one shared rest.
    dtk missed the `lis` of the first copy at 0x801D29C8, so `config.yml` has a `ha` entry for it.
  - `fn_801D1B88`, `fn_801D1F68`: the view direction is read through a `const Vec3&`.
  - `fn_801D2A14`: the cosine is stored through a reference, so its address is made before the call.
  - `fn_801D2198`: the velocity vector is declared before the backward direction; the copy into the physics is written out.
  - `fn_801D11C0`: the distance takes two actors (`ActorDistanceSquared`).
