---
unit: game/fn_8019dff0
symbol: fn_8019DFF0
status: near-match
score: 120/131
updated: 2026-12-18
levers: [struct-copy-block-move, local-declaration-order, reference-temp]
---

# fn_8019dff0

## Summary

`MiniGame::CRingsGameReferee::RenderTextOverActor(CActor*, const char*)` (PS2 name, high).
It projects the actor position (+1.25 in Y) through a copy of the camera view and draws
centred text. Exact size and stack layout now match. What remains is GPR colouring of the three
incoming arguments.

## Attempts

- 2026-12-18: rewrite. The view is a 440-byte struct assigned from `cam + 616` (retail uses the
  block-move `li r11,432; addic.` loop plus a 2-word tail, not a hand loop).
  `TextRenderParams` is 64 bytes and declared before the view (SN lays out locals in declaration
  order: params@8, view@72, pos@512, screen@528, w/h@544). `cam` is loaded before the
  `IsDead` virtual call. `_g_Game` is `extern char*` used directly. Half-width/half-height are
  new temporaries, so `textW`/`textH` are not stored back. Pos is copied through a
  `const vector3&`, which fixes the `addi r7`/`addi r30` order. `verify_unit.py` → `120/131`
  (was size 520/524).
- 2026-12-18: residue. Retail colours self=r26, target=r28, text=r27, &textH=r25; ours gives
  self=r28, text=r27, target=r25, &textH=r26. From `x.i.lreg`, self and text each have 5 refs
  over 108 insns, and target has 3 over 72. Retail's order (target > text > self > &textH) needs
  target at ≥4 refs and self at ≤4. Tried without effect: plain or assigned `pos`, the
  `vtbl`/`cam` load order, an inlined `IsDead` expression, the `!= 0` form, and moving
  `tpos` before the view copy (worse, 112).

## Blockers

- Register-allocation priority of the incoming arguments (global.c `allocno_priority`). Some
  source shape moves one reference from `self` to `targetActor`. Next: the permuter, once
  `pyelftools` is installed.

## Sources

- `GC source code/NGC_GNU_SRC/NGC/gcc/global.c`, `flow.c` (`REG_N_REFS += loop_depth`).
