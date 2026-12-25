---
unit: game/shimmer_effect_draw
symbol: fn_801F3208
status: near-match
score: 0/2
updated: 2026-12-24
levers: []
---

# shimmer_effect_draw

## Summary

Drawing of the shimmer effect, two almost equal functions. Earlier attempts are in [enemies_minigame_ai_camera](../enemies_minigame_ai_camera/index.md).

## Attempts

- 2026-12-24: 17 more forms of the scale and of the first `SetWarp` (inline functions, plain division, scale used at once): 88 (`fn_801F3A50`) and 106 (`fn_801F3208`) stay the best.
- 2026-12-24 (match/sounds2): not worked on in this pass; 106 (`fn_801F3208`) and 88 (`fn_801F3A50`) remain. Call targets checked: 0 wrong.

## Blockers

- Retail hoists one 1.0 to `f26` and uses it for both divisions and the last warp value. Ours has one hoisted copy (`f25`) and loads a second (`f26`) in the loop, which costs `f22`, `r15` and 32 bytes of the frame. Best idea: find what makes the second division a different value for the compiler; it stands behind the branch in `Height()`.
