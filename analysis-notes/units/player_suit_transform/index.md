---
unit: game/player_suit_transform
symbol: fn_80188810
status: matched
score: 185/185
updated: 2026-12-21
levers: [SetVelocity inline, nested grip inlines, -mps-float]
---

# fn_80188810

## Attempts

- 2026-12-21: 185/185. `-mps-float`, own `.rodata` 0x8027C2D8-0x8027C2E8.
- `HasGrip()` starts from `true` and clears it when the call fails, which puts the `li 1` before the call.
- `SetVelocity(const vector3&)` takes the address of the local before `AddPhysics` runs; a plain
  assignment through `Velocity()` takes it after.

## Blockers

- None (resolved 2026-12-21).
