---
unit: game/player_cliff_detection
symbol: fn_8016859C
status: open
score: 252/290
updated: 2026-12-21
levers: [const float locals, tagged matrix constructor, -mps-float]
---

# fn_8016859C

## Attempts

- 2026-12-21: the old source described another function and was replaced. By its callees this is the
  player's Render (machine hot point, invulnerability flash, `CActor::Render`). With `-mps-float` the
  instructions agree 290/290; only frame offsets differ (`verify_unit` scoring 252/290 in a scratch build).
  Levers that worked: `const float side/drop/angle` locals give the `.rodata` order and the `lis r29` held
  across the scale call; the Z rotation is a matrix constructor that stores zeros first.

## Blockers

- Retail frame is 216 bytes, ours 208: one unused 4-byte slot sits at 152(r1), before sin/cos at 156/160.
  A `volatile float` local after the rotation gives zero masked differences, but `tools/lint_fakes.py`
  blocks volatile locals, so it was not used. Ruled out: tag, enum and by-reference constructor
  arguments, angle wrapper classes, axis switch, by-reference helpers for the link, hot point and actor.
- When promoted: `.rodata` 0x80279ED8-0x80279EF4.
