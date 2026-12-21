---
unit: game/fn_8016d0f8
symbol: fn_8016D0F8
status: matched
score: 201/201
updated: 2026-12-21
levers: [shared look code with fn_8018988c, by-value setter, -mps-float]
---

# fn_8016D0F8

## Attempts

- 2026-12-21: 201/201. `-mps-float`, own `.rodata` 0x8027A130-0x8027A148. Adapted from the
  matched sibling `fn_8018988c` (same `Look`, `RotateX`, `RotateY`).
- The eye position goes through `SetEye(vector3 point)` with a by-value argument (the extra copy at
  r1+40), and the valid flag is a separate player field stored after the position.

## Blockers

- None (resolved 2026-12-21).
