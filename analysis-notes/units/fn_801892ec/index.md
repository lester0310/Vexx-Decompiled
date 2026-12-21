---
unit: game/fn_801892ec
symbol: fn_801892EC
status: matched
score: 183/183
updated: 2026-12-21
levers: [real class layout, temp slot reuse, rodata split]
---

# fn_801892EC

## Attempts

- 2026-12-21: 183/183. Stack slots fixed the shape: `position` is declared after
  `v = Transform().Rotate(v)`, so it reuses the slot of the freed temporary, and the collision
  source is a named local while the difference, sum, angles and normal share one temporary slot.
- `const float radius = 0.2f` is declared first to give the retail constant order.
- `Angles()` returns a reference and is taken before `FaceNormal`; a `SetYaw` inline scores lower.

## Blockers

- None (resolved 2026-12-21).
