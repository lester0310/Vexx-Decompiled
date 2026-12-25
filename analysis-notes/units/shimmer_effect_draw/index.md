---
unit: game/shimmer_effect_draw
symbol: fn_801F3208
status: near-match
score: 0/2
updated: 2026-12-24
levers: [shared-camera-variable]
---

# shimmer_effect_draw

## Summary

Drawing of the shimmer effect, two almost equal functions. Earlier attempts are in [enemies_minigame_ai_camera](../enemies_minigame_ai_camera/index.md).

## Attempts

- 2026-12-24: 17 more forms of the scale and of the first `SetWarp` (inline functions, plain division, scale used at once): 88 (`fn_801F3A50`) and 106 (`fn_801F3208`) stay the best.
- 2026-12-24 (match/sounds2): not worked on in this pass; 106 (`fn_801F3208`) and 88 (`fn_801F3A50`) remain. Call targets checked: 0 wrong.

- 2026-12-24 (match/draw): about 130 forms. `fn_801F3A50` 88 to 84, `fn_801F3208` 106 to 99: **one** variable `camera` for the main camera and the camera of the loop
  (retail keeps both in `r28`). The cause of the rest is now known, from the RTL dumps and the compiler source:
  - `cse_end_of_basic_block` follows a skipped block only when its label has **one** use. In our code the block `if (_g_pMaterialManager) renderDeferred(...)` is skipped, so the 1.0 of the second
    division and the last value of `SetWarp(0, ...)` become one register that lives over a branch, and `loop.c` may not move it (`reg_in_basic_block_p`).
  - Test only: anything that ends the basic block chain at that `if`, in both arms, gives 5 (`fn_801F3A50`, 525/524) and 29 (`fn_801F3208`, 530/530) with the shared camera. Forms that do it:
    a dead `else began = 0;`, an inline function that returns 0 or 1 in `if (f()) {}`, a `do {} while (0)`. All are stand-ins and are not kept.
  - No effect: nested or doubled tests, helper with `return`, constructor and destructor object, `&&`, `||`, `?:`, static class functions, a `stage` variable in the condition, `warps` or `warpCount` tests in
    `SetWarp` and `SetWarpCount`. Worse: one inline function for all three warp calls (156; it makes `stfs` with an offset, retail has `stfsx`), warp by reference, structure or pointer.
  - The last 5 of `fn_801F3A50`: retail copies the zero (`fmr f13,f31`) for the two last values in the else arm. The copy stays when that zero is a variable of the function that is set again later
    (test: 2 left, two `stfs` instead of `stfsx`).

- 2026-12-24 (match/shimmer2): about 150 more forms, no allowed gain: 84 (`fn_801F3A50`) and 99 (`fn_801F3208`) remain. Source unchanged.
  - The `prism_blur_draw` form (`u0`, `v0`, `u1`, `v1` declared before the `if`, set to 0 and 1 in the else arm) gives 95 to 102. Only `u0` and `v0` shared: 84 to 92. One inline draw function for both arms: 166 to 183.
  - No effect or worse for the manager call: inline function with early return, returned bool or pointer, getter, bool method (96), `switch` (98), `while`, stage or on/off parameter that folds away (99 to 120).
  - `SetWarp`/`SetWarpCount` with index tests, a clamp on one side, or a clamp function: 84 or worse. A clamp on both sides in `SetWarpCount` (`if (count < 0) count = 0; else if (count > 4) count = 4;`)
    gives 71 and 95, but nothing in retail shows a clamp and the order of the stores gets worse, so it is not kept.
  - New evidence: the PS2 code (`python3 tools/names/ps2_disasm.py PostRenderAfterOverlays__17CShimmerEffectPS2Fv`) has a block at this place, between `GetViewToWorldMatrix` and `SetWarpCount`:
    `if (state == 1) { time += frame time; x = 20 * k * sin(time); y = 20 * k * cos(time); }`, and x and y go to `SetWarp(0, x, y, k, 1.0f)`. The GameCube code has constants there.
    Test only: an `if/else` at this place that sets an unread float in both arms gives the same 5 and 29 as the dead `else` (13 if only in the loop arm, 73 if only in the else arm). A plain `if` without `else` has no effect.
    So a leftover of this animation is a possible cause, but the PS2 block has no `else` and does not prove the form.
  - With that test block, no form of the two zeros (own variables, shared `u0`/`v0`, set in both arms of a condition) removes the last 5 of `fn_801F3A50`.

## Blockers

- Which code of the original ends the block chain at `if (_g_pMaterialManager)`, and which later use keeps the zero in its own register. Perhaps one cause: a flag or debug value that left no instructions.
