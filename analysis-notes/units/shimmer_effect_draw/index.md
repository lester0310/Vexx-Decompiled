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

## Blockers

- Which code of the original ends the block chain at `if (_g_pMaterialManager)`, and which later use keeps the zero in its own register. Perhaps one cause: a flag or debug value that left no instructions.
