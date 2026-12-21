---
unit: game/fn_8017124c
symbol: fn_8017124C
status: matched
score: 224/224
updated: 2026-12-21
levers: [inline nesting fixes stack slots, quaternion rotate, -mps-float]
---

# fn_8017124C

## Attempts

- 2026-12-21: 224/224. `-mps-float`, own `.rodata` 0x8027A2F0-0x8027A2F8.
- The locals of an inlined function are addressed straight off r1, while locals of the outer
  function get a pointer register. Each inlined function's frame is one block that can reuse a
  freed slot only if it fits. That fixed the nesting: `PolePoint()`, `Orientation()` and
  `quaternion::Yaw()` (which calls `Rotate`) are separate inlines, called as
  `m_pole->Orientation().Yaw()`. A single `Heading()` inline is too big for the freed slot.
- `Rotate` declares `uv` and `uuv` first and assigns the cross products afterwards, then reuses
  `axis` for the sum.
- `self->Angles().y = yaw - m_poleAngle`: a `SetYaw(float)` inline does the subtraction too early.

## Blockers

- None (resolved 2026-12-21).
