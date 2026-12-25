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

- 2026-12-24 (match/draw): `fn_801F2008` still 69 of 270, about 100 forms, source unchanged. New: a small plain color class (no copy constructor) passed **by value** as a temporary,
  `fn_80012AD8(Color(red, green, blue, ...), ...)`, gives retail's color at 80(r1) and the right stack offsets (test `ct_tv`: 88 differ, 271 instructions). The matched-in-part twin `fn_8007C52C` of
  `scene_post_processing_sounds_suite` calls it by value too, and the PS2 code passes the color by value. One problem is left there: gcse moves the address `r1+80` out of the loop into `r30`
  (retail: `addi r3,r1,80` in the loop), and the registers shift by one.
  - Seven color classes (constructor, initializer list, destructor, assignment, derived, byte array, plain) by value and by reference, as temporary, variable or from a helper function: 81 to 105.
    Four forms of the alpha value and two inline functions for the position: 88 to 104. The camera block as an inline function is not expanded, because of its function statics (233 to 245).
  - Next: find why the address of the by-value copy goes through a pseudo register (`prepare_call_arguments` code in `calls.c`, `rtx_cost > 2`), while the address of the block-mode color goes straight to `r3`;
    compare the `.rtl` dumps of both. The same answer should help `fn_8007C52C`.

## Blockers

- 69 of 270, 16 without the stack offsets: the color must be at 80(r1), after the vectors of the camera block. Best idea: the color is passed by value (see the last attempt).
