---
unit: game/player_water_submerge
symbol: fn_80178FF0
status: matched
score: 146/146
updated: 2026-12-21
levers: [Orientation/Yaw/Rotations inlines, -mps-float]
---

# fn_80178FF0

## Attempts

- 2026-12-21: 146/146. `-mps-float`, own `.rodata` 0x8027A5E8-0x8027A5F0.
- Reuses the inline set from `fn_8017124c`: `Orientation()`, `quaternion::Yaw()` and `Rotations()`.
- The yaw needs its own named local. Written as one `return` expression, or with a named
  quaternion, the stack slots move.

## Blockers

- None (resolved 2026-12-21).
