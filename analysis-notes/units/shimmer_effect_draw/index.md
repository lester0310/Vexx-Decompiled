---
unit: game/shimmer_effect_draw
symbol: fn_801F3208
status: near-match
score: 0/2
updated: 2026-12-25
levers: [shared-camera-variable]
---

# shimmer_effect_draw

Joined into [ShimmerEffectPS2](../shimmereffectps2/index.md) on 2026-12-26; new attempts go there.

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
- 2026-12-24 (Fable pass, match/fable-shimmer): 23 measured forms, source unchanged: 84 (`fn_801F3A50`) and 99 (`fn_801F3208`) remain. Test forms only, none kept:
  - **`fn_801F3A50` is 0 of 525 with two inferred pieces**, so its last 5 are explained. (1) The known dead `if/else` (`float ax; if (self->state == 1) ax = 1.0f; else ax = 2.0f;`), once in the loop arm
    after `getViewMatrix` and once **anywhere** in the else arm (first statement, before `getViewMatrix`, or even after `SetWarp(1, ...)`: all 0). Only in the loop arm: 8.
    (2) A float variable of the function that is assigned inside the argument and again in the tail: `float zero;` ... `SetWarp(1, 1.0f, 1.0f, zero = 0.0f, 0.0f);` ... `zero = 0.0f; fn_800137F8(1, 1, 0, 1.0f, zero, ...)`.
    `fn_801F3208` with both: 27 of 530. Piece (2) alone, without the dead block: 79 and 97.
  - Mechanism of `fmr f13,f31; stfsx f13` (dumps `-dj -ds -dG -dt`): the four stores of the else arm are `stfsx`, so all four float arguments were constants when `SetWarp` was inlined
    (`integrate.c` `try_constants` changes the index register to `16` only when the whole store stays valid; a float constant makes it fail. A variable as argument gives `stfs f,16(rN)`, which is why the
    earlier "zero as a variable" test left 2). An assignment used as argument value (`zero = 0.0f`) returns the constant to the inliner (`store_expr`), and also sets a pseudo that lives past the block.
    In cse2 the load becomes a copy of the 0.0 of `beginMaterials` (`f31`), and the long-lived pseudo becomes the head of the class (`make_regs_eqv`: used outside the path and last used later), so the
    stores keep it. A literal gives a block-local pseudo; cse2 replaces it by `f31` (our `stfsx f31`). gcse is not involved: it only shares the `lis`.
  - The dead block acts in cse1 only: its two arms are deleted right after cse1 (`delete_trivially_dead_insns`), before gcse and cse2.
  - `fn_801F3208`, the 27 that remain with both pieces: retail reads `_s_pPostProcessing` in the else arm through the `lis r29` of the function start (ours: `lis r9` at the start and a new `lis r30` in the else arm,
    one instruction more), so the constant 1 is in `r30` (ours `r29`), and the zero copy is `f11` (ours `f13`). In the cse2 dump of `fn_801F3A50` the else arm uses the start's register (reg 93), in `fn_801F3208` it does not.
    Removing one label on the way (the fog test, test only) does not change it, so it is not the path limit of 10.
  - No effect on `fn_801F3208`: place of the dead block in the else arm (four places, all 27), block only in the loop arm (28).
  - Best next idea: (a) for `fn_801F3208`, compare the cse2 path from insn 40 (`high` of `_s_pPostProcessing`) to the else arm between the two functions; the `missing` flag form is the only source difference
    on that way (`r31` = `missing` is the index 0 in the else arm, so the flag form is right in kind). (b) Find the real statement behind piece (2): a value that is set in the `SetWarp(1, ...)` call of the else arm
    and again before the last `fn_800137F8`; and behind piece (1): it may stand at the end of the else arm, not only at the manager test.
- 2026-12-25: 60 more forms (scratch copies, `tools/search/variants.py`), source unchanged: 84 (`PostRenderAfterOverlays`) and 99 (`PostRender`) remain.
  - **The dead block needs no `else`.** After `getViewMatrix`, in both arms, these give the same 5 and 29: `if (state == 1 && self->user) x = ...`, `switch (state) { case 1: ... case 2: ... }`, `else if`, and
    `x = state == 1 ? a : b`. A plain `if (state == 1)`, `IsActive()` and `state == 1 || state == 2` have no effect (84, 99). The PS2 game has `if (state == 1)` with the animation of the warp at exactly this place,
    so an animation whose values are no longer used, with one more condition, is the most likely original. The second condition is a guess.
  - The assignment in the argument (`zero = 0.0f` in `SetWarp(1, ...)`) is still needed for 0 of 525. It works even when the last `fn_800137F8` does not read `zero`. No natural source found: `u0`/`v0` or all four shared with the loop arm
    9 to 16, `half` 5, `amount` 6, `zero` used in the warp matrix 5.
  - `PostRender` with both pieces: 27 of 530, all from one cause (the `lis` of `_s_pPostProcessing` is loaded again in the else arm, and the registers move). 22 forms of the `missing` test and of `level`: 27 at best, others 29 to 54.
  - State: `PostRenderAfterOverlays` could match with two inferred values (a kind approved before), but the unit would stay open because of `PostRender`. No request made; not applied.
- 2026-12-26 (work/open2): about 90 more forms, source unchanged: 84 (`PostRenderAfterOverlays`) and 99 (`PostRender`) remain. The levers of `ParticleContainer` and `Portal` (a parameter or an address by `const&`):
  `SetWarp` with every group of its four floats by `const float&`: x and w 81 and 98, all others 84 to 117 and 110 to 133; not kept, because it changes the other three warp calls too and is no exact form. `quotient` by reference 84 to 110.
  The address taken of `target`, `scaleX`/`scaleY`, `u0`-`v1`, `x0`-`y1`, `lastCamera` no effect; of `self` 100, of the iterator 102; the manager test in an inline function with `T* const&` 84 (before) and 86 (after); 60 combinations of these 84 at best.
- 2026-12-26 (Fable): `PostRender` 99 to 82 with ordinary C++, then `PostRenderAfterOverlays` **exact (525/525)** with two inferred values; `PostRender` 3 of 530 with the same values (not in the source). Unit 1 of 2, not promoted.
  - **The camera test inside the level test** (commit `2befe6ae`, ordinary C++): `if (level && (camera || !cameras.empty())) { if (Camera(level, 0)) missing = 0; if (!missing && count) {...} }`. Retail jumps from the level test
    and the list test straight to the end. With the flat form the label of `if (!missing ...)` has 3 uses, which ends the block chain of cse2 (`cse_end_of_basic_block` follows a jump only to a label with one use), so the `lis` of
    `_s_pPostProcessing` from the start is not used again in the else arm. Alone: R 99 to 82.
  - **Piece 1** (inferred, both arms, after `getViewMatrix`): `float speed; if (self->state == 1) speed = 1.0f; else speed = 2.0f;`. A test whose arms only set a value that nothing reads stays a block boundary until jump2 (after both
    scheduling passes and the allocation) and leaves no instruction. Retail's order needs that boundary there. The PS2 game has `if (state == 1) {...}` (the warp animation) at this place.
  - **Piece 2** (inferred): `float zero;`, `zero = 0.0f;` before the second `SetWarp` of the else arm and again before the last `DRAW_ClearScreen`. It gives retail's `fmr f13,f31` and two `stfsx f13`. Without a second
    assignment there is no copy (5 different); a read of `zero` at the end gives 67 to 75.
  - Measured: base A=84 R=99. Pieces 1+2: A=0, R=27. Pieces + nested test: A=0, R=3. Nested test alone: A=84, R=82.
  - **The 3 left in `PostRender`**: retail has `fmr f11,f31; stfsx f11` twice, we have `f13`. With `zero = 0.0f; do { } while (0);` the copy is born early and gets `f11` (so the cause is the place of the copy in sched1: before or next to
    the store of 0.5 in `f13`), but the barrier also holds in sched2 and 10 to 17 differ. Forms measured with the pieces and the nested test: place of piece 1 in the else arm (6 places) 3; a loop that never runs for piece 1, 3 to 16;
    dead tests of `self->state` 24 to 87, of `width`/`matrix` 5 to 47, of pointers 3, of floats 33 to 72, of members of the post-processing object 71 to 72; `zero = 0.0f` as a statement in three places 3; two variables 3;
    `one = 1.0f` 4 and 7; `float zero = 0.0f` at the top 21; `zero` passed to `Begin` 5; a local inline `SetWarp` with written parameters 5 or 72 to 80; dead `zero = 0.002f; zero = 0.4f;` before the camera split 25 to 46;
    `missing` as the warp index 3 (5 without `zero`); `register float zero __asm__("fr11")` and `("43")` 3 (the pin has no effect on the copy; `"f11"` does not compile).
  - Not disproved: in retail the `lis` of the constants 0.002 and 0.4 are not in the block of the else arm at sched1 (two instructions less in the integer unit puts the copy one place earlier in `PostRender` only).
  - Request for approval (`PostRenderAfterOverlays`, commit `9c4437aa`): kind "inferred value that nothing reads" (`Light`, `PlayerObject` case 85, `snapshot_filter_reset`, `CountdownDisplay`, `PlayerClimb`, `Level`,
    `actor_collision_response`). Without it 84 of 525. The function draws the heat shimmer after the overlays: it copies the frame, sets two warp layers and draws the particles through an indirect texture. Both values are guesses,
    change nothing at run time, and a port can drop them. Decision: with the coordinator.
- 2026-12-26: the project owner approved the exception of `PostRenderAfterOverlays`, to be reviewed again later (recorded in `AGENTS.md`). Rebuilt and measured again by the coordinating session: same results with and without.
- 2026-12-26 (Fable, second run): `PostRender` still 3 of 530 with the two values (82 in the source). Nothing new in the source.
  - The first scheduling pass has the whole else arm in one block, from the call in `getViewMatrix` to the test of `_g_pMaterialManager`; the test of `speed` is not a block boundary there (it is gone before), although the function needs it (without it 66).
    The copy `zero` is issued in cycle 11, after the store of 0.4; retail needs it one or two cycles earlier (then it overlaps 0.5 in `f13` and 0.4 in `f12` and gets `f11`). It waits for nine other instructions of the integer units and has the lowest priority (12).
  - The copy depends on the call before it (a register that crosses no call must not be moved over one), so `adjust_priority` runs for it. It would get the highest priority if `zero` were set once and live at the end of the block; but the block contains the call of the particles, and a value that lives over it needs a saved register.
  - Measured (R): the constants 0.002 and 0.4 in variables before the test of `speed` 3; changed by the test (`if (state == 1) { small = 0.0f; part = 0.0f; }`) 11 (only registers `r25`/`r29` change); the same before the camera split 3; tests of `camera` or `level` at four places of the else arm 3
    (they are folded), of `self->state` 24 to 87; a test that reads `zero` after the second warp 71 to 72.
  - `.rodata` 0x80287EA8 (272 bytes) is not only this unit's: it starts with the `x_debug.hpp` strings and "Post: Shimmer created/destroyed" of the original file, then floats, then "Blocking on an async load for CRC=%x.". Not owned.

## Blockers

- `PostRender`: only the register of the zero copy (`f11` in retail, `f13` here), 3 instructions. See the bullet of 2026-12-26.
