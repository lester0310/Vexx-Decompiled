---
unit: game/fn_80179ca8
symbol: fn_80179CA8
status: matched
score: 280/280
updated: 2026-12-21
levers: [-mps-float, inline scope for a temporary, own rodata]
---

# fn_80179CA8

## Attempts

- 2026-12-21: rewritten on top of the class layout and quaternion helpers of `fn_8017124c`, which is the
  same routine for sitting on a pole. The direction to the pole must be computed in its own inline
  (`YawFrom`), so that its vector is freed and `SetPosition` reuses the slot at `88(r1)`.
  `verify_unit.py` → `280/280`.

## Blockers

- None (resolved 2026-12-21).
