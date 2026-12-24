---
unit: game/enemies_wallclimber_dialog_countdown
symbol: enemies_wallclimber_dialog_countdown
status: open
score: 37/42
updated: 2026-12-24
levers: []
---

# enemies_wallclimber_dialog_countdown

## Summary

Three subjects: the picture that slides in and the countdown display (0x801E6E30-0x801E86D4), `CWallClimber`, which is the hold of the player on a wall and not a creature
(0x801E86D4-0x801E9718), and the two hands on a ledge (0x801E9718-0x801EB928, class `LedgeHands`, INFERRED).
Types: `src/game/countdown_display.hpp` and `src/game/enemies_wallclimber.hpp`. All of the unit needs `-mps-float`: retail reserves 8 more bytes for each saved float register.

The score counts functions with equal instructions, relocations masked. Every constant that a function reads was also compared with the retail image.
`verify_unit.py` shows fewer, because the unit does not own its `.rodata` in `splits.txt` yet.

## Attempts

- 2026-12-24: rewritten in full; 11 to 37 of 42. What the hard functions needed:
  - `fn_801E94B4`: the place of the float parameters between the integer ones changes the order of the first register copies. All floats come before the masks.
  - `fn_801EAE7C`, `fn_801E9984`: a vector whose z is read back from the stack was filled in the order z, x, y.
  - `fn_801E9984`: the two calls of the side stand in a `?:`. With `if`/`else` both results share one stack slot.
  - `fn_801E9B04`: angle and point are stored by one inline (`Place`). The separate inlines use another stack slot. The limits are `const float` in the inner block.
  - `RotateY` copies x and z first (`fn_801E9B04`, `fn_801EA1A4`, `fn_801EB168`).
  - `fn_801EA1A4`: the second distance is a named vector in an `else` block; with an `else if` the comparison goes through `mfcr`.
  - `fn_801E7924`: the test for the point is an inline that returns `bool`, and the split is a `?:`.
  - `BuildText`: the loop over the decimals counts down.
  - Material and face tests are written out in the condition, with the material read through an inline.
- 2026-12-24: `fn_801E6E58` differs in one word only: retail has `lis r11,-32728` (0x8028) without a relocation in the split object. Our word is the same address after the link.
  Its constants are in the order 1, 0; retail has 0, 1. 72 orders of the stores and a `const float` zero did not give both.
- 2026-12-24: `fn_801E87E0` (`CanGrab`), 11 instructions: place of `li r0,0` in the two inline tests, and `mfcr r3; clrlwi r3; mr r11,r3` for the last comparison.
  Tried without effect: about 900 combinations of `if`, `?:`, `||`, named `bool` and `int` results in the three inlines.
- 2026-12-24: `fn_801E8C94` (`Move`), 11 instructions: `r26` and `r27` exchanged and one store placed later. The constant 0.01 is last in retail and fifth here, so the step is probably written in another way.
- 2026-12-24: `fn_801E6F30` (constructor), 12 instructions, all around the comparison `rate > 0`. Here it stands before the start values of the slide. The constants show that it stands after them in retail,
  but then 16 instructions differ (`mr r25,r7` and the arguments of the name). Tried: other signatures, inline functions for name and time, other orders of the slide.
- 2026-12-24: `fn_801E894C` (`CanGrabNearby`), 53 instructions, mostly registers; ours is 12 bytes short. Retail keeps two copies of the address of the probe (`r30`, `r24`), sets the result to 0 after the place is copied,
  and sets it to 0 again after the second move. Constant 4 comes before -1 in retail. Tried without effect: other places of the result, `bool`, early `return`, an inline for the whole test, a named reach.
- 2026-12-24 (integration): split by constant runs into eleven units, `main.dol` SHA-1 OK. Matched: `dialog_background_slide`, `countdown_display`,
  `countdown_display_end`, `countdown_display_render`, `wall_climber_collision`, `wall_climber_vectors`, `enemies_wallclimber`.
  Open: `countdown_display_create` (`fn_801E6F30`), `wall_climber_move` (`fn_801E87E0`, `fn_801E894C`, `fn_801E8C94`),
  and `wall_climber_attach`: its three functions match, but its `double` needs an 8-aligned section and its constants start at 0x80287594.
- 2026-12-24: more forms without gain. `fn_801E6E58`: the constant 0 must be created before 1. Every store order, `const float` at four places with all
  uses, and a "set state" function (five forms in six orders): best stays 1. `fn_801E6F30`: 96 places and types of `countsDown`; compared after the slide
  is initialised 30 differ. `fn_801E87E0`: 60 forms of the two material tests and nine of the last comparison: best stays 11.
- 2026-12-24: `fn_801E87E0` 11 to 9 differences (4 of them branch offsets of one missing instruction): `CanHold(material)` tests `!material` first, and
  `CanHold(hit)` has two returns. Left: retail makes the last comparison in `r3` and copies it to `r11`. `-limit <= dot` gives this copy, but turns the operands
  round (2 differ). About 250 forms tried. `fn_801E8C94`: 0.01 is a named constant (`kWallGap`) defined after the function, so the order of the constants now agrees;
  still 11 registers. `fn_801E6F30`: 220 forms of the slide setup, none better than 12.
- 2026-12-24: `fn_801E6E58` matched, `countdown_slide_update` is complete, with one exception (delegated decision): `float part = 0.0f;` in the empty case 0, which nothing reads.
  - Levers: the store orders, `const float` and "set state" functions above, and today 32 more forms: a default value at the top, in the cases and in both arms, helpers for the ratio and for
    the end of a state, and the local used in every combination of the later stores. All that use the local change the code (5 instructions or more); all others give the constants 1, 0.
    Without the line, the code is the same and only the two constants are exchanged, so the image is wrong.
  - Earlier approvals of the same kind: `phase` in `player_claw_slash`, `level` in `snapshot_filter_reset`, `pairs` in `light_manager`.
  - The function moves a slide in and out of the screen; case 0 is "hidden". The line runs no instructions, and a port can drop it.
  - The missing reference at 0x801E6EDC is in `add_relocations`.
- 2026-12-24: `fn_801E87E0`, 60 more forms: six of `CanHold(hit)` (default value, `||`, `?:`) with ten of the last comparison (two arms, named `bool`, inline functions, `!(a < b)`). Best stays the
  source as it is (6 places without branch offsets). A default value or `||` in `CanHold(hit)` gives 9. None makes the copy from `r3`.
