# fn_8018f2d0 near-match: 163/165 (2026-12-17)

`fn_8018f2d0` (`fn_8018F2D0`, 0x8018F2D0, 660 bytes) is still `NonMatching`.
The source in `src/game/fn_8018f2d0.cpp` now scores **163/165**, up from 159,
with zero asm. Every register matches retail.

Work files: [`analysis-notes/work/fn_8018f2d0-2026-12-17/`](../../runs/sessions-work/fn_8018f2d0-2026-12-17/README.md).

## Residual

One pair of adjacent instructions is swapped at +0x1ec, right after the `y`
copy in the shear block:

| Retail | Ours |
| --- | --- |
| `fmr f0,f1` | `fmr f0,f1` |
| `fmuls f10,f10,f0` (c0 = M10*y) | `lfs f9,0x18(r31)` (M12) |
| `lfs f9,0x18(r31)` (M12) | `fmuls f10,f10,f0` (c0) |
| `lfs f8,0x1c(r31)` ... | `lfs f8,0x1c(r31)` ... |

Everything else, including the rest of the block, matches.

## What moved it from 159 to 163

The 159 source reused `b0` for `M[1][2]` (`c0 = b0 * y; b0 = out->M[1][2];`)
so combine would not fold `c0`. That merged M10 and M12 into one register
(f9 instead of retail's f10). The 163 source:

1. Gives `M[1][2]` its own variable (`b2`). `c0` stays `fmuls` because
   `f11 = out->M[0][0] * x + b0 * y` expands `M00*x` first. combine then tries
   that product first and folds it, giving `fmadds(M00, x, c0)` as in retail.
2. Reads `x` through its own pointer: `const float* w = &offset.Z; float x = w[-2];`.
   Each of `p`, `q` and `w` is used once, so combine folds every address back
   to a stack offset (no `addi`). CSE does not forward the stored value through
   a pointer-plus-offset address, so `x` stays a real load
   (`r184=[r1+0x48]`, sched1 slot 18). It counts in local-alloc, where it supplies
   the extra insn that sets retail's FPR map. Reload then finds `x` in f13,
   which already holds that stack word (`offset.X = zero` stored f13), and
   deletes the load. Final code is unchanged.

This is the load counterpart of the vanishing-copy lever in
[fn_8018afb4](../fn_8018afb4/2026-12-17-match.md): an insn that exists in sched1
and local-alloc but not in the output. See playbook §2.9.

## Why the last pair does not move

Priorities come from the scheduler's own dependency tables
(`-dS -dR -fsched-verbose-5`. Note the dash: ProDG ignores `=5`). They are
in `work/.../dumps-v163/x.i.sched2`, block 11.

| Insn | What | sched1 prio | sched2 prio |
| --- | --- | ---: | ---: |
| 452 | `lfs f9` M12 | 8 | **12** |
| 456 | `lfs f8` M13 | 8 | 12 |
| 464 | `lfs f11` M00 | 7 | 11 |
| 466 | `fmuls f10` c0 | 6 | **10** |

* The `y` copy (insn 444) carries the inner loop's `LOOP_END` note, so it is a
  scheduling barrier. Everything after it becomes ready on the same cycle
  (t=14 in sched2), and the higher priority goes first: M12, then c0 on the FPU
  in the same cycle.
* `insn_cost` clamps any adjusted cost of 1 or less to **1**, so anti and
  output dependences from hard-register reuse also lengthen chains. M12 → c2 →
  f5 → (f9 reuse) M21 load gives 12. c0 → f11 → (f10 reuse) M20 load gives 10.
  These chains follow from retail's registers, so no register-neutral change
  can reverse them.
* By hand, with the dependency table: if **c0 itself** were the sched2 barrier,
  the next ten insns come out exactly in retail order (M12 15, M13 16,
  M00+c2 17, M02+c3 18, M03+f11 19, M11+f5 20, f4 before M01 by dependent count).
  Retail therefore most likely had a loop note directly before c0.
* That conflicts with combine. Retail's fold needs the `M00*x` insn, and so the
  M00 load, before c0 in RTL. A barrier at c0 would keep the M00 load
  above c0 in both passes, but retail loads M00 after M12 and M13. Moving the
  note to c0 from an insn that reload deletes doesn't work either:
  after any barrier, sched1 also picks M12 (8) before c0 (6).
* local-alloc's `update_equiv_regs` moves a load down to its single use only
  for pseudos that live in more than one block (`REG_BASIC_BLOCK < 0`), so it
  cannot move M00 here.

The open question is how retail kept `c0` as `fmuls` while computing it
**before** `M00*x`. That needs a combine blocker that leaves `b0` and `y` set once.
In the simulator, setting either one again makes it global and gives 20–22
register mismatches. `asm` blockers are not allowed.

## Sweeps (best score each)

| Sweep | Variants | Best | Notes |
| --- | ---: | ---: | --- |
| s7, s8: natural form plus preloads | 576 + 2,304 | 149 | |
| s10: inner `do {} while (0)` wrappers | 152 | 144 | barriers break the schedule |
| s11: shear-block statement orders | 2,520 | 153 | never retail registers |
| s12, s13: `x` via `p->X` / `q[-1]` | 360 | 144 | `x` forwarded, or `q` materialized |
| **s14: `x` through its own pointer `w`** | 180 | **163** | `s14_YZEX_wZ2_yx_m0` |
| s15: `b0` reused for `M20` | 180 | 136 | `b0` global |
| s16: every single move and empty-loop insertion on the 163 source | 842 | 163 | no improvement |
| s17: all `M1j*y` first, `y` reused for `z` | 192 | 134 | |

## Ideas not yet tried

1. A combine blocker for `c0` that does not add a set of `b0` or `y`, for example a second
   use of `c0` that disappears after combine. No candidate is known.
2. A basic-block boundary between `c0` and the M12 load that survives
   through sched2 and disappears afterwards. LOG_LINKs never cross blocks, so
   combine could not fold `c0`, and sched2 schedules block by block. `jump2`
   runs **after** sched2 and deletes a jump to the next insn, but the jump has to
   survive every earlier jump pass first.
3. Rebuild the shear block as an inline helper with parameters, as in the 159
   source. Parameter copies change both the RTL order and the loop notes.
