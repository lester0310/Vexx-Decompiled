# player_respawn_point

- status: matched
- score: 1/1 (`fn_80187A78`, 495 instructions)

PS2 name `CPlayerObject::CommonClimbAdvance` (medium). It moves the player along a wall they climb; the old name of the unit is wrong. Built with `-mps-float`.

## Attempts

- 2026-12-24: written from the retail code, exact. What it needed: two inline functions around `SetPosition(fn_8017416C())` and `fn_801746A0(fn_801744CC())` (separate
  temporaries, addresses computed again), the position of the hand as a named variable before the difference, and the rest of the function inside
  `if (move.x != 0 || move.y != 0)` instead of an early `return`.
- 2026-12-24, exception (delegated decision): `unusedCollision`, 104 bytes. Levers: about 650 forms of scopes, named and unnamed temporaries, reference-bound
  temporaries and by-value parameters; without the object 11 places differ (frame and stack offsets). Earlier approvals of the same kind: the unused vector in
  `enemies_creature_contact` and the unused array in `enemies_creature_update`. It never runs any code, and a port can drop it.
