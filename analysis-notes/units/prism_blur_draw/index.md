---
unit: game/prism_blur_draw
symbol: fn_801F2008
status: near-match
score: 1/2
updated: 2026-12-24
levers: []
---

# prism_blur_draw

## Summary

Drawing of the prism edged blur. Earlier attempts are in [enemies_minigame_ai_camera](../enemies_minigame_ai_camera/index.md).

## Attempts

- 2026-12-24: the color declared before the loop, before the camera block or at the start, with `VertexColor` and with a plain type: 39 to 94 differ. At the start of the function the frame is right (416), but the color then has the first stack slot instead of the last.
- 2026-12-24: `fn_801F2008` still 69 of 270. No gain: camera block as an inline function, strength as an inline function, draw call or color in 14 kinds of inline function. A color type with an `int` member (union) does get 80(r1) as in retail, because a
  register-mode object cannot reuse the slot of a vector, but its address then goes into `r31` and the frame stays 408 (94 differ). With the vectors and one more vector at function scope the frame is right (55 differ, 7 instructions too many; not a real form).
  Next: a color type that stays in memory (block mode) and still does not reuse the slot: byte array, derived class, class with a destructor. Prepared, not run.

## Blockers

- 69 of 270, 16 without the stack offsets: the color must be at 80(r1), after the vectors of the camera block. Best idea: the slots of these vectors are still in use when the color gets its place, so the camera block may be part of a larger scope.
