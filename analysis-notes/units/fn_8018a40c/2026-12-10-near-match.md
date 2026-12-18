# fn_8018a40c — near-match state 2026-12-10 (730/746, size exact)

Unit is still `NonMatching`. `src/game/fn_8018a40c.cpp` = `best24` (copies in
`analysis-notes/work/fn_8018a40c-2026-12-10/`). Pure C++98, 0 asm, frame 456,
all callee-saved GPR/FPR assignments match except the two regions below.

## Levers that worked this session (93 → 75 diff lines, 745 → 746 insns)

| Symptom | Fix |
| --- | --- |
| Retail post-loop `lfs f0,1436(r31)` + `fmr f10,f0` (one insn missing) | Read the member twice: `f12_post = *(float*)(self+1436) * C3D0;` and later `if (*(float*)(self+1436) < C3C0)`. CSE keeps one load, and the second read becomes the `fmr` copy. |
| Post-loop `fdivs f1`/`fmuls f1,f1` and zero compare in `f1` | Reuse one variable: `float f1_post = C3C0; if (f12_post < f1_post) ...; f1_post = f12_post / C408; f1_post *= C40C;` |
| `bge` falls through to the `else` arm (`r22 && |f29| < C3EC`) | `float absF29; if (r22 != 0 && (absF29 = (f29 < C3C0) ? -f29 : f29, absF29 < C3EC)) {...} else {...}` (comma expression; the `goto` form gives the same code) |
| `horizVec.z` store late / `start.x` loaded after `hv->y` store | `float sx = start.x;` **before** `horizVec.x = -start.z;`, and declare `vector3* hv = &horizVec;` *after* the x store. Declaring `hv` first lets loop-invariant motion hoist `addi r30,r1,176` and loses the `mr r29,r30` Cross copy. |

## Remaining diffs

**R1, prologue (0x58).** Retail order is `li r0,0; stfs f0,0(r9); cmpwi r11,0; lis r21`; ours puts the `stfs` after `lis`. The `lis r21` is a GCSE-PRE insertion at the end of block 0. Permuting the four statements and rewriting `sPtr`/`st`/timer (ternary, pointer, temp, `volatile`) changes nothing. Loading `sPtr` after the store fixes the store order but moves the `lwz` (725/746).

**R3, timer block 0x5f8–0x63c.** Retail has `spd` in f28 and the hoisted zero in f27. Global-alloc priority (`floor_log2(n)*n/L`; refs are post-sched1, live length is from flow):

- zero = 17 refs over 514 insns (0.132);
- `spd` = 8 refs over 246 insns (0.098), so it loses f28;
- `spd` needs ≥ 11 weighted refs.

Things tried:

- **`do{}while(0)` around the use** gives the refs, but its loop notes are a sched barrier. Retail interleaves the timer `lfs`, the vecA stores, the interblock-hoisted `addi r29/r27`, `fmuls spd` and `fsubs f31` in one block (0x614–0x644).
- **Wrapper from the block head with `if (!(timer <= 0)) goto skip;` before the end** (`gw_g1`, 728/746). The schedule and `spd`/zero now match. Two side effects:
  - the timer `lis` pseudo (7 refs) outranks the `r22` flag, so r21 and r22 swap;
  - the `z0` CSE temp outranks `f11_2`, so f10 and f11 swap.
- **Combined wrapper depths:** no setting satisfies all the orderings retail implies:
  - `spd` > zero;
  - timer `lis` < `r22`;
  - `f11_2` > `z0` > C3C4.
- **`spd = -spd; vecA.z = spd;`** gives 12 refs and retail's callee-saved set, but the `fneg` is then in place (`sq_a`).
- **Also tried, no effect:** copy temporaries, reference aliases and a manual NormalizeVec inline do not change `spd`'s refs or live length. Moving `f11_2` next to its use is not hoisted back by interblock sched (633/746).

Conclusion: retail's source very likely has a structure that gives `spd` and `f26`
extra weighted refs without mid-block loop notes. The double `do{}while(0)` that
`best24` still uses on `rot.y += f26` stands in for the same unknown. Not found yet.

## Update 2026-12-17: 734/746 (`best-734of746-zt-w1.cpp`, now in `src/`)

Starting point: scratch `build/fruit/k41.cpp` (733/746). It fixed the R1 prologue with a `do {} while (0);` after `st = 0;`, and `spd` was already in f28.

| Symptom | Fix |
| --- | --- |
| Timer compare `fcmpu f12,f10`: ours compared against the hoisted zero `f27` | One local zero for the vecA stores and the compare: `float z = C3C0; float tm = lbl_802A7A1C; vecA.x = z; pa->y = z; ... if (tm <= z)`. Loading the timer into `tm` without `z` is not enough. |
| Double `do{}while(0)` around `spd *= f11_2; vecA.z = -spd;` | A single wrapper now gives the same result. With no wrapper the score drops to 722 (`spd` loses f28). |

**Remaining (12 insns, 0x5f8–0x63c).** This is the scheduling problem from R3.

- Retail hoists `addi r29,r31,328` / `addi r27,r1,208` into the vecA block, and puts `fsubs f31` after the `fneg`. The wrapper's loop notes stop both moves.
- Global allocation numbers registers differently: retail has C3C4 = f9, `f11_2` = f11, timer = f12, `fneg` = f13; ours has f11 / f12 / f13 / f0.
- Moving `f31 = C3C4 - f31/C3FC` to each position from vecA to after the wrapper gives ≤ 734.

The open problem is still a way to give `spd` extra weighted refs without a loop note.

The RTL dump flags (`-dg -dl`) write no files when passed through `ngccc.exe` under wibo.

## Update 2026-12-17 (b): 739/746 in `src/` (`best-739of746.cpp`), still NonMatching

### Compiler facts, read from SN's GCC source (`GC source code/NGC_GNU_SRC/NGC/gcc`)

1. **Ref weights.** `toplev.c` calls `recompute_reg_usage(insns, 1)` just before `local_alloc`, *after* `sched1`. Each ref counts `+= loop_depth`, where the depth comes from the loop notes **at that insn's post-schedule position**.
   - `live_length` is also post-schedule: haifa updates `REG_LIVE_LENGTH`.
   - local-alloc doubles it for `REG_EQUIV` constant loads.
2. **Global priority.** `int(floor_log2(n)*n/L*10000)`; ties go to the lower allocno.
3. **`find_reg`.**
   - Pass 0 considers only hard regs already in `regs_used_so_far`, and skips `regs_someone_prefers`.
   - A free `hard_reg_copy_preferences` reg then overrides the pick.
   - Preferences come only from `set_preference` (one side a hard or local-alloc'd reg, the source's first operand) and from `expand_preferences`.
4. **Loop notes are a sched barrier.** A loop note in the middle of a block makes the next insn depend on everything before it (`reg_pending_sets_all`).

### What the 739 shape is

- The block from `q` to the timer branch is wrapped from its head: `do { q; z; tm; vecA.x/y; spd *= f11_2; f31 = 1 - q; vecA.z = -spd; if (!(tm <= z)) goto skipA; } while (0); { body } skipA:;`. The division `q = f31/C3FC` is split out so `fdivs` stays first and `fsubs` lands after `fneg`, as in retail.
- GPR ladder fixes:
  - a `do{}while(0)` around the flag's `if (spd2 < C3F0)` body (r22);
  - around the `if (hit)` body (r23, `start` pointer);
  - a double one around the `f1_scale = C3C4` else branch (r24).
- Result: every instruction is in retail order. Every GPR and callee-saved FPR matches.

**Remaining:** `z` (zero, rotDiff compare and vecA stores) is f11 and `f11_2` is f10, where retail has f10 / f11. That's 7 instructions.

- Priorities are `z` 13/33 = 1.18, `f11_2` 5/11 = 0.909, `C3C4` 7/16 = 0.875. Retail needs `f11_2` > `z` > `C3C4`, or a preference.
- With per-block depths, `z = 4 + 3w`, `f11_2 = d1 + w`, `C3C4 = 2·d1 + w` (`d1` = F block, `w` = main block). **No depths satisfy all three.** `C3C4`'s two refs in the F block on L = 16 always outrank `f11_2`.
- So retail needs either a preference that sends `z` to f10 or `f11_2` to f11, or a pseudo split we can't see (for example a copy deleted as `fmr f10,f10`).
- Tried without success:
  - operand order of the compares and the multiply;
  - `z` copies and their placement (CSE propagates them);
  - inline helpers (copies are gone before the ref count);
  - F-block and deep main wrappers (`wd_6_2`: all FPRs right, but the timer `lis` reaches 10 refs and the GPR chain becomes infeasible);
  - a 40-iteration hill-climb over 12 wrapper toggles. It plateaued at 739.

**Alternative base: `tw_3_0-topblock-wrapper-schedule-exact.cpp`.** It wraps the whole loop-top block (loop start to the `normalHoriz` test, depth 5) with no main wrapper. The **schedule matches everywhere** and only registers differ. It may be a better starting point if the `z`/`f11_2` preference is found.

**Tools:** `cc1plus-dump.sh` calls `cc1plus.exe` directly, which produces `.greg`/`.lreg`/`.sched` dumps; the `ngccc` driver drops them. `alloc_priority.py <cpp> <hardregs>` prints priorities.

## Update 2026-12-17 (c): float registers solved at depth 6; integer ladder blocked by parity (paused)

`src/` is unchanged at 739/746. Everything below is saved in `analysis-notes/work/fn_8018a40c-2026-12-10/`; `scripts/README.md` lists the tools.

### 1. The f10/f11 swap is priority-only
The `.greg` preference tables show that no allocno in this region prefers f10 or f11. The only preference is C3FC → f1, which reaches it through `expand_preferences` from `rotDiff`'s call-return copy.

In SN's `global.c` **every pseudo with refs is an allocno**, local-alloc'd ones included. A local's hard reg is still converted by `set_preference`, though.

So retail must allocate `f11_2` before `z`, and `z` before or tied with C3C4 (ties go to the lower pseudo number).

### 2. The only small depth solution is a=2, w=6, d1=4
- **a:** fabs block, left as is.
- **w=6:** the whole timer block wrapped 4×.
- **d1=4:** the `f13_2`/`f11_2`/`f30_2` block (+ `f30_2*=f30_2`) wrapped 2×.

With these depths, `f11_2` = 10/11 (27272), `z` = 22/33 (26666) and C3C4 = 14/16 (26250).

`w6d4-fprs-exact-gpr-ladder-off.cpp` (from `wd_6_2`): **every FPR matches**. The only diffs are r21–r25.

### 3. The main block can't be split
`hs-split-fprs-exact-addi-late.cpp` puts `q`/`z`/`tm` before the wrapper. It gets exact FPRs, because `f11_2`'s live length drops to 8. But a mid-block loop note makes the next insn depend on **every** earlier set (`haifa-sched.c:3809`, true deps), including the 17-cycle `fdivs`. That pushes the two PRE `addi`s after `fmuls`.

No split point keeps retail order, because the PRE `addi`s are emitted at block end and scheduled up between the stores.

### 4. Integer-ladder arithmetic (lengths fixed by the schedule)
Retail order is p180 (r25) > p838 (r24) > p836 (r23) > p85 (r22) > p832 (r21). Lengths: 512 / 1158 / 1202 / 1358 / 1230.

With w=6, p832 = 10 refs (int pri 243).

| Pseudo | Needed refs | int pri | How |
|---|---|---|---|
| p180 loop counter | 7 | 273 | Unchanged |
| p838 C3C4 addr | 10 | 259 | Single `E` wrapper (`f1_scale = C3C4`) |
| p836 `start` ptr | **10** | 249 | **Not reachable, see §5** |
| p85 flag | 11 | 243 | Ties p832 at 243 and wins on the lower pseudo number. `R1` with 4 wrappers (`r22 = 1` at depth 6). |

- `lad-4-1-0-ladder-732.cpp`: p838/p85/p832 are right; p836 = 9 is too low.
- `l2-5-2-2-1-ladder-735.cpp`: with S1 doubled, p838 = p836 = 11 and p85 = 12 are in order below, but p180 must then be ≥ 8.

### 5. Blocker: p836 parity
p836 refs are:
- the GCSE copy `mr r23,r11` (depth 1);
- the S1 store pair `stw 4/8(r23)`;
- the Cross load pair `lfs 4/8(r23)`.

Wrappers add to both members of a pair, so the total is always odd and 10 can't be reached.

Tried:
- **`do { i++; } while (0)`:** no effect. The counter is a fused decrement-and-branch `jump_insn` at the loop back edge (depth 2).
- **Wrapping the whole InitV/FindClosest block** (`lad3.py`): fixes parity, but the block's schedule and the PRE `lis` placement change (705).
- **Wrapping `InitV` only:** +1 insn, because CSE1 stops at `LOOP_END` (`cse.c:8554`), so `f31` = 0.0 is no longer reused.
- **Pre-reading `start.y` before `Cross`** (8 variants in `lad4.py`): the read is deleted as dead (CSE1 can't cross `LOOP_END`), or `start.z`/`start.x` fold into direct `r1` frame loads, or size grows.

### Next options
- (A) Find a parity fix that leaves code unchanged: diff the RTL of `lad3` hw=1 against the unwrapped version.
- (B) Find a different FPR solution that keeps w=3 (the 739 GPR ladder).
- (C) Register fn_8018a40c as blocked at 739.
