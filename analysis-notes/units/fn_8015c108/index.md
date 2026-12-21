---
unit: game/fn_8015c108
symbol: fn_8015C108
status: matched
score: 159/159
updated: 2026-12-20
levers: [mps-float, inline-setter-store-order, named-temp-fpr-priority, reg-dead-sched1-weight]
---

# fn_8015c108

## Summary

Draws a string right-to-left twice through `fn_800B2334`
(PS2: `CFont::PrintString(const char*, const CFont::CPrintParameters&)`):
first a black drop shadow offset by `2*scale`, then white text, with the
alpha byte set from `alpha * 255.99f`. Needs `-mps-float` (frame 304 = 10
saved FPRs at 16 bytes each). Every instruction is right except one extra
`mr r10,r11` and an r10/r11 swap on the `2.0f` `lis`/`lfs`.

## Attempts

- 2026-12-18: rewrote from scratch. Layout: `PrintParams` (64 B at 8(r1)),
  `Color col` (72), and the halfword bitfield `CharStr { c:8; term:8; }` (76)
  give the `lhz/rlwinm/sth` and `lbz 77/or/sth` bitfield updates. The
  pointer loop `for (p = str+len-1; p >= str; --p)` gives `cmplw`. With
  `-mps-float` the frame is 304, which matches retail (without it the frame
  is 224). Levers that moved the score:
  (1) new `float sx/sy` locals instead of reassigning the `scaleX/scaleY`
  parameters gives retail's f30/f29/f28/f27/f26 for the parameters;
  (2) an inline `Color::Set(r,g,b,a)` that stores `a` first gives retail's
  hoist order (`addi r31` before `strlen`, `li r22,0` before `li r24,-1`)
  and its store order;
  (3) a named temporary `unsigned char ab = (u8)(alpha*255.99f)` swaps the
  alpha and 255.99 FPRs to retail's f23/f22.
  `verify_unit.py` → `FAIL size 640/636`. Line diff: one extra
  `mr r10,r11`; the `lis/lfs` of `2.0f` uses r11 where retail uses r10;
  two `lfs` and a `li` move by one slot under sched2. The `.rodata` loads
  differ only by relocation (our `.rodata+N` against retail `lbl_80275368..84`).
  Tried with no effect: every legal order of the sx/sy/spacing/startX/startY
  statements, random orders of the params setup, `flen` temporaries,
  `offset` temporaries, `startX +=`, and `(len - 2.0f)` forms.

- 2026-12-20: **MATCHED 159/159.** Traced the `480`/`483` sched1 collision in
  `haifa-sched.c` (`rank_for_schedule` + `find_insn_reg_weight`): because `str + len`
  was hoisted by `loop.c` to the end of block 0, `REG_DEAD(len)` sat on `str + len`
  instead of `xoris` (`482`) before sched1. That left `INSN_REG_WEIGHT(482) == +1`,
  tying `floatsidf2_loadaddr` (`483`), which then won on `depend_count` (3 vs 1) and
  issued right after `480` (`load2`). Writing `const char* end = str + len;` right
  after `int len = x_strlen(str);` puts `REG_DEAD(len)` on `482` before sched1,
  giving `INSN_REG_WEIGHT(482) = 0 < 1` so `482` beats `483`, separates `480` and
  `483`, eliminates `mr r10,r11`, fixes the `2.0f` `r10`/`r11` swap, and moves
  `li r11,1` before `lhz`. Added `fn_8015c108.o` fixups for `CGame::ScreenWidth`
  and `CGame::ScreenHeight` in `tools/sym_fixups.json`.

## Blockers

- None (resolved 2026-12-20).

- The extra `mr r10,r11` comes from the third int→float conversion
  (`(float)len`). Its `floatsidf2_loadaddr` scratch pseudo (no code) is
  born in the same sched1 cycle that the second conversion's scratch dies
  (cycle 29: `480` load2 + `483` loadaddr3). Local-alloc's
  INSN_SCHEDULING fake-lifetime check (`local-alloc.c` ~1489) then avoids
  r11 and picks r10. `reload_cse` turns the unspec into a copy from r11,
  which still holds the equal value. Retail probably gave it r11, so the
  insn became a no-op, and the `2.0f` lis took r10. To fix it, sched1 must
  leave at least one insn between load2 and loadaddr3.
- `.rodata` ownership: needs the split
  `.rodata start:0x80275368 end:0x80275388` (double 0x4330000080000000,
  640, 480, 0.7, 2.0, 0.5, 255.99; same values and order as ours). The
  source uses literals, not `extern lbl_`.

## Sources

- `analysis-notes/evidence/compiler-lever-playbook.md` (-mps-float row).
- Sibling, not yet matched: `src/game/fn_8015c890.cpp`, `src/game/fn_8015e98c.cpp`.
