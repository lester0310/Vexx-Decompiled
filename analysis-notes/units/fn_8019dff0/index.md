---
unit: game/fn_8019dff0
symbol: fn_8019DFF0
status: matched
score: 131/131
updated: 2026-12-18
levers: [struct-copy-block-move, local-declaration-order, reference-temp, live-arg-jump2-noop-move]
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
- 2026-12-18 (matched 131/131, promoted): 2-line fix — virtual call at `vtbl + 796` takes `targetActor` as arg 2 (`int (*checkActor)(void*, void*)`, called as `checkActor(self + adj, targetActor)`). Because `r4` already holds `targetActor` on entry, post-`sched2` `jump2` (`JUMP_NOOP_MOVES` / `find_equiv_reg`) deletes the redundant `mr r4, r28` before `blrl`, while raising `targetActor` from 3 → 4 refs (`allocno_priority` 416 → 1111) to win `r28`, occupying clock-2 `iu2` to push `mr r27, r5` to clock 3, and shortening `text`'s live range so `text=r27, self=r26, &textH=r25`. `verify_unit.py --all` → `OK fn_8019DFF0 131/131`, `asmcheck.py` → 0 asm.

## Blockers

- None (matched 131/131).

## Sources

- `GC source code/NGC_GNU_SRC/NGC/gcc/global.c`, `flow.c` (`REG_N_REFS += loop_depth`).
