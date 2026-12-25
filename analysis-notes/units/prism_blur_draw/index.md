---
unit: game/prism_blur_draw
symbol: fn_801F2008
status: exact, not split
score: 2/2
updated: 2026-12-24
levers: [color class by value, loop count set before an earlier if]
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
- 2026-12-24 (match/prism2): **`fn_801F2008` 69 to 0, unit 2 of 2** (`check.py`, `order.py`, `calls.py`, lint clean; `verify_unit.py` and the image were not run). The form of the twin `fn_8007C52C`:
  a color class with a constructor, passed by value as a temporary, alpha cast to `unsigned char` (with `int`: 2 differ), and `int steps = 16;` near the start of the function, before `left` to `bottom`
  (just before `lastWidth` or the camera: 3 differ; directly before `left`, `inset`, `strength` or `red` all give 0, so the exact place is not known). `strength` must be declared outside the loop (inside: 11 differ).
  `DrawScreen` is a second name for `fn_80012AD8`, because the shared header declares it with a reference.
  `constants.py` lists 9 differences, all of them names of the function statics (no value differs).

## Ranges to own (for the split)

- `.rodata` 0x80287D28-0x80287D70: our 0x48 bytes are equal to the retail image. `lbl_80287D6C` in `symbols.txt` has size 0x9C and must be cut to 4 at 0x80287D70 (the "x_debug.hpp" strings that follow are not in our object).
- `.bss` 0x8031ED34-0x8031ED54: `lastPosition`, its guard, `lastRotation`, its guard; same order and sizes in our object.
- `.data` 0x802A7E30-0x802A7E38 (strength 0.95, moved flag 0) is still read through `extern`.

## Blockers

- None for the code. The split and promotion are open.
