---
unit: game/player_cliff_jump
symbol: fn_8016A064
status: matched
score: 161/161
updated: 2026-12-21
levers: [inline Decay/Min/Max, member access after AddPhysics, -mps-float]
---

# fn_8016A064

## Attempts

- 2026-12-21: 161/161. `-mps-float`, own `.rodata` 0x80279F84-0x80279F90.
- `StopSideways()` reads `m_sideways` and the 0.0 itself. Passing them as parameters loads them
  before the `AddPhysics` call.
- `Decay()` takes `m_horizontalSpeed` straight from the member, and the scale is a named local.

## Blockers

- None (resolved 2026-12-21).
