---
unit: game/player_cliff_drop
symbol: fn_80169CA0
status: matched
score: 174/174
updated: 2026-12-21
levers: [vector3::SetComponent inline, -mps-float]
---

# fn_80169CA0

## Attempts

- 2026-12-21: 174/174. `-mps-float`, own `.rodata` 0x80279F6C-0x80279F78.
- `self->Velocity().SetComponent(heading, current + step)`: as a `vector3` method, the target speed is
  evaluated after `Velocity()` calls `AddPhysics`. A setter on the player evaluates it too early.
- `gain` and `step` are separate locals.

## Blockers

- None (resolved 2026-12-21).
