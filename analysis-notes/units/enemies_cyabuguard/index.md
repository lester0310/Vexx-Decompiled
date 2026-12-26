---
unit: game/enemies_cyabuguard
symbol: enemies_cyabuguard
status: matched
score: 40/40
updated: 2026-12-21
levers: []
---

# enemies_cyabuguard

## Summary

Mode-table entry points: each runs one virtual function of the creature. Plus the idle exit and a ground probe.

## Attempts

- 2026-12-21: Wrote all 40 functions on the shared `src/game/creature.hpp` (virtual table at offset 608). fn_801CD650 needs a `const Vec3&` to the position taken before the scale, so its three loads move above the stores. Hash OK. Result: matched, 40/40.
- 2026-12-25: Exception for `CliffCheckSphereCast` (80/80), approved by the coordinating session under the delegation of 2026-12-23. The function asks whether there is ground in front of a guard: a sphere cast down.
  1. Levers: a plain `CCollision` (104 bytes) gives 68/80, the frame is 24 bytes too small; nine other forms failed too (creature round, `sessions/2026-12-25-creature-classes.md`).
  2. Earlier approvals of the same kind (stack that nothing uses): `player_respawn_point` (104 bytes), `enemies_creature_contact` (16), `enemies_creature_update` (96), `game_controllers_front` (32).
  3. Port: the 24 bytes hold nothing; use a plain `CCollision`. What stood there is not known.
- 2026-12-25: The exception for `CliffCheckSphereCast` is **withdrawn**. The 24 bytes are the reserve of `-mps-float` for 3 float registers. With the flag, a plain `CCollision` is exact (80/80). See [`2026-12-25-paired-float-flag.md`](../../sessions/2026-12-25-paired-float-flag.md).
