---
unit: game/enemies_minigame_ai_camera
symbol: enemies_minigame_ai_camera
status: open
score: 61/64
updated: 2026-12-24
levers: [mps-float, non-inline-destructor, inline-float-parameters, late-array-declaration]
---

# enemies_minigame_ai_camera

## Summary

The computer opponent of the jinxed minigame (0x801F06C4-0x801F10D4) and four screen effects: motion blur, tinted blur, shimmer and snapshot
(0x801F10D4-0x801F4698). Types: `src/game/minigame_ai.hpp` and `src/game/minigame_effects.hpp`; most names there are INFERRED.
All 64 functions are written, 60 are exact. Must be built with `-mps-float`: without it 54 are exact, and no function needs it off.

## Attempts

- 2026-12-24: 44 to 60 of 64. Measured with masked relocations against the retail object, on single-object compiles with `-mps-float`. The values
  of the constants were compared with the retail image apart from that, and agree in the 60 exact functions. Not linked.
  What the hard functions needed:
  - View copy (`fn_801F10D4`, `fn_801F1A6C`, `fn_801F259C`): `~view()` is an external function (`__dt__4viewFv`). An inline destructor keeps a `mr r31,r11`.
  - `u0, v0, u1, v1` declared before the `if`/`else` and set in both arms gives the `fmr` copies.
  - `beginMaterials()`: a non-const `float value = 0.0f` inside the inline function stays in `f31`.
  - `fn_801F0C50`: the three equal steps are one inline function with a `float` parameter.
  - `fn_801F2BAC`: four empty `mtctr; bdnz` loops are the constructors of arrays that are declared after the first calculations. Constants as
    parameters of an inline function live longer, so the loop pass moves them out; written out they are loaded in the loop.
    `const float range = 6.0f` keeps the order 6, -3 in `.rodata`.
  - `fn_801F16C8`: fields written one by one with an index that grows, and `count + 1` in the call instead of a last `++count`.
- 2026-12-24, open: `fn_801F2008` (270 instructions, same length; 16 differ apart from stack offsets, 70 with them). The frame is 408, retail 416: the color is at 16(r1), in the slots of the
  vectors of the camera block, and in retail at 80(r1). Also `lfs` of 255 and 0.5, `li r31,0` and two `fmr` are in another order.
  Tried: 1536 orders of the local floats, vectors in the block or in the function, a separate difference vector, 9 ways to make the
  color with 4 kinds of color class, by value and by reference. Vectors in the function give the frame 400 or put the address in a register.
- 2026-12-24, open: `fn_801F3208` (530, ours 533) and `fn_801F3A50` (525, ours 527). Same cause in both: retail moves the one 1.0 out of the camera loop into
  `f26`; ours moves one copy and loads a second one in the loop, because the 1.0 for the height is shared with the last value of
  `SetWarp(0, ...)` in another basic block. That costs `f22` and `r15`, and the frame is 792 instead of 760. In the other arm
  retail also has `fmr f13,f31` for the two zeros. `SetWarpCount(2)` as a function moved the 2 out of the loop, as in retail. Tried: scale through
  an inline function, division, one named 1.0 at three levels, 132 forms of `SetWarp`, all orders of the products.
- 2026-12-24, open: `fn_801F43CC` (11, ours 8). Retail keeps `self` in `r30` over the only call and never uses it: a trace of deleted code. As a test only (not
  kept), a read of a field after the call with a condition that changes only a local (`int i = *(int*)self; if (i) i = 0;`) is exact, 11/11. An unused
  call of `Onto()` or `Source()`, a plain unused read, an empty `if`, an empty inline function and an empty loop give 8 instructions. An approval would
  be of the kind given to `swoosh` and `player_claw_slash`; not requested here. What stood there is not known.

## Constants

The strings of `fn_801F18B4`/`fn_801F192C`, `fn_801F2468`/`fn_801F24E0` and `fn_801F30DC`/`fn_801F314C` stand in retail before the constants of the draw
functions in front of them. So these constructors and destructors were probably inline in their classes, and each effect was its own file.
In our object they come after. The other constants of the exact functions have the retail order.

| Run | Values | Functions |
|---|---|---|
| 80287AA8 | 0 | 070C |
| 80287B1C-B4C | 0.1, 3.5, 5, 0, 0.20944, 1.527163, 1.61443, 0.25; 0.85; 0.35, 0, 0.25, 0.1 | 08D8; 0B44; 0C50 |
| 80287B80, 80287B84 | 0; 0 | 0ED0; 1048 |
| 80287BF8-C48 | two strings; 0, bias, 1; 255, 1 | 18B4, 192C; 10D4; 16C8 |
| 80287CE8-D6C | two strings; 1A6C; 2008 | 2468, 24E0; 1A6C; 2008 |
| 80287E08-E78 | two strings; 259C; 255, 0.5, bias, 0, 0.125, 6, -3, 0.0174533 | 30DC, 314C; 259C; 2BAC |
| 80287F18-F88 | two strings; 0, 1, 0.5, bias, 0.002, 0.4, 0.1 (twice) | shimmer; 3208; 3A50 |
| 80288028, 8028802C | 0; 1 | 43F8; 4508 |

`lbl_8027D4E0` (0) and `lbl_8027D4E4` (0.95) belong to another unit.

## Split, 2026-12-24

The unit is now fourteen units, one for each run of constants. The declarations are in `src/game/minigame_decls.hpp`.

- Complete (10): `snapshot_filter_reset`, `minigame_ai`, `minigame_ai_modes`, `minigame_ai_setup`, `motion_blur_render`, `motion_blur`, `prism_blur`, `radial_blur`, `shimmer_effect`, `snapshot_filter`.
- Open, all functions exact: `motion_blur_draw` and `radial_blur_draw`. Their constants hold a `double`, so the section would end 4 bytes too late: the next bytes in
  retail are the string "Blocking on an async load..." from another part of the original file.
- Open, functions differ: `prism_blur_draw` (`fn_801F2008`), `shimmer_effect_draw` (`fn_801F3208`, `fn_801F3A50`).
- The eight "Post: ..." messages stand before the constants of the drawing functions in retail. They are `extern const char` here, and no unit owns them.

## fn_801F43CC, exception (delegated decision), 2026-12-24

- Exact (11/11) with `ScreenLevel* level = self->level ? self->level : screenEffects->level;` after the call. Nothing reads `level`.
- Levers: 28 forms. Exact: this one, the same with an `if`, and `int i = hasSource; if (i) i = 0;`. All others (early returns, empty `if`s, inline checks and calls, `switch`,
  casts to a second base class, structure copies, `Onto()` and `Source()` with an empty check) leave no trace, or other instructions. Without the line: 8 instructions of 11.
- Earlier approvals of the same kind: `phase` in `player_claw_slash`, `pairs` in `light_manager`. As there, retail proves deleted code and not what it was.
- It runs no instructions, so a port can drop it. The first function calls the base class (`fn_80218A28`) and does nothing else.

## fn_801F2008, second attempt, 2026-12-24 (no gain, still 16 differ)

- The camera block as an inline function (203), the drawing or the color as an inline function (17 to 34), `const int steps` (46): no better.
- A plain color type without a copy constructor, with an initializer list, puts the color at 80(r1) as in retail (this compiler gives such a variable its place last). But
  `&color` then stays in a register: two more saved registers, frame 424, 44 differ. The same type with separate stores is at 16(r1) again.
- So look for a form that keeps the plain type and computes the address again before each use.
