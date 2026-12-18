# fn_8018f2d0 untested ideas & new 163/165 form (2026-12-18)

Still blocked at **163/165** (`src/game/fn_8018f2d0.cpp` unchanged; pure ISO C++98, 0 asm).
All three untested ideas from [2026-12-17-near-match.md](2026-12-17-near-match.md) plus
`b0` reuse variants were explored with ProDG 3.9.3 in `$TMPDIR`.

## Summary of results

| Direction | Variants | Best | Outcome |
| --- | ---: | ---: | --- |
| 1. Inline helper / `MatOps::Translate*` | 35 | 163/165 | `ih_pqw_b0`, `ih_pqw_y_first_x_arg`, `ih_v163_loop_wrap` reproduce exact v163 (`first@01ec`); authentic `MatOps::Translate*` shapes give 652–696 B. |
| 2. Combine blockers on `c0` (no 2nd set of `b0`/`y`) | 26 | 129/165 | `(double)`, `union`, `-(-x)`, `*1.0f`, `&c0`, struct/dtor, `inline mul`, `do {} while (0)` all either fail to block `combine` (664–672 B, spilling `f31`) or alter the opcode (`+ zero` emits `fmadds`, 660 B, 129/165). |
| 3. Post-sched2 / `flow2`-eliminated BB split | 240+ | 130/165 | **Mechanism works** (exact 660 B, `-96` frame, `stmw r30`, `c0` unfolded and emitted before `M12`!), but fails allocation and `reload_cse_regs` (see below). |
| 4. `b0` reuse before `f11` (`M13`, `M00`, `M01`, `M02`, `M03`, `M20`..`M23`, `M30`) | 52 | **163/165** | **New 163/165 form (`b0_m13`)**: exact instruction order for all 165 insns including `fmuls` before `lfs f9, 24(r31)`; only `b0` is `f8` instead of `f10` at `+0x1d4` and `+0x1ec`. |
| 5. `b0` reused for `M20` + `do {} while (0)` / nested barrier on `c0` | 1,067 | 139/165 | Resolves the combine contradiction (barrier on `c0` + `c0` unfolded), but `b0` (`r174`, `set 2 times; dies in 2 places`) is skipped by `local_alloc` and assigned by `global_alloc` (`preferences` tied to `c0`'s reg). `c0` loses `local_alloc` priority to `M12`/`M13`/`M11` even under `do { ... } while (0)` depth 1–4. |

## Notable findings

### A. Second 163/165 source: `b0` reused for `M[1][3]` (`b0_m13`)

Starting from `v163`, computing `float c0 = b0 * y;` and reusing `b0 = out->M[1][3];`
before `f11 = out->M[0][0] * x + c0;` (and replacing `b3 * y` with `b0 * y`) gives:

- **163/165**, `first@01d4`, exact **165/165 instruction order** (matches `+0x1ec`–`+0x290` completely).
- Mechanism:
  - `flow` keeps `b0` (`r174`) **local** to block 11 (`set 2 times; dies in 2 places`).
  - `combine` refuses to fold `c0` into `f11` (`use_crosses_set_p`).
  - In `sched2`, `c0` (`451`) gains an anti-dependence `451 -> 459` on the `M13` load (`f8`, prio 12), raising `prio(c0)` from 10 to **13 > 12 = prio(M12)**.
- Residual: `b0` is `f8` instead of `f10` at `+0x1d4` (`lfs f8,16(r31)`) and `+0x1ec` (`fmuls f10,f8,f0`).
- **Exact `-dl -dg` cause (`d_m13/x.i.greg`):**
  ```
  ;; 17 regs to allocate: 83 87 85 86 174 94 162 163 165 155 90 161 157 82 88 156 89
  ;; 174 conflicts: 83 171 174 175 176 183 184 185 186 187 199 1 32 33 41 42 44 45
  ;; 174 preferences: 40
  174 in 40  (f8)    // b0 = M[1][0] at +0x1d4 AND M[1][3] at +0x1f4 (single pseudo!)
  185 in 42  (f10)   // c0 = b0 * y at +0x1ec (dies at +0x20c f11)
  186 in 41  (f9)    // M[1][2] at +0x1f0
  187 in 44  (f12)   // M[1][1] at +0x210
  188 in 43  (f11)   // M[0][0] at +0x1f8
  199 in 40  (f8)    // c3 = b0 * y (ties r174 preference to f8)
  ```
  - `r174` (`b0`) is skipped by `local_alloc` (`set 2 times; dies in 2 places`) and allocated by `global_alloc`.
  - It is preferred to `40` (`f8`) by `r199` (`c3 = b0 * y`) and **conflicts with `42` (`f10`)** because `r185` (`c0`, in `f10`) is live across `r174`'s second set (`M[1][3]` at `+0x1f4`, before `f11` kills `c0` at `+0x20c`).
  - More fundamentally, because `r174` is a single unsplit pseudo covering both `+0x1d4` (`M[1][0]`) and `+0x1f4` (`M[1][3]`), `b0_m13` structurally cannot emit `f10` at `+0x1d4` and `f8` at `+0x1f4`. (Same structural limit applies to `b0_m12`/`v159` and `b0_m00`/`m00_ld1`.)
- Same mechanism tested for other targets:

| `b0` reused for | `b0` reg (`+0x1d4`) | `c0` reg (`+0x1ec`) | `c0` before `M12`? | Score |
| --- | --- | --- | --- | ---: |
| `M[1][3]` (`b0_m13`) | `f8` | `f10` | **Yes** (prio 13 > 12) | **163/165** |
| `M[1][2]` (`v159`) | `f9` | `f10` | **Yes** (prio 13 > 12) | 159/165 |
| `M[0][0]` (`m00_ld1`) | `f10` | `f4` | **Yes** (prio 12 == 12, wins tie) | 152/165 |
| `M[0][1]` (`m01_ld1`) | — | — | — | 147/165 |
| `M[2][3]` (`m23_ld1`) | — | — | — | 141/165 |
| `M[2][2]` (`m22_ld1`) | — | — | — | 140/165 |
| `M[2][1]` / `M[3][0]` | — | — | — | 139/165 |
| `M[2][0]` (`m20_ld1`) | `f8` | `f8` | No (`M00` first; `M20` prio 8) | <137/165 |

### B. Reusable lever found: `flow`-dead cycle / `flow2`-eliminated BB split

Putting a non-constant integer self-cycle across an `if` right after `c0`:

```cpp
int d = (int)self; int e = (int)out;  // declared before x_sin
...
float c0 = b0 * y;
if (out != 0) { d = d + e; }
```

Verified pass trace (`d_se_out`):
- `cse1`, `gcse`, `loop`, `cse2`, `thread_jumps` keep the branch (`d = d + e` is a non-constant self-reference).
- `flow` deletes `d = d + e` (dead after the `if`) but leaves `cmpwi (449)`, `jump_insn (450)`, and `code_label (455)`.
- `combine` cannot fold `c0` across the BB boundary (`LOG_LINKS` do not cross blocks).
- `local_alloc`, `global_alloc`, `reload`, `reload_cse_regs` see two blocks (`BB11` / `BB12`).
- `flow2` deletes `450` and `449`, leaving `(code_label 455 ... [num uses: 0])` — **0 extra instructions** in final output (exact 660 B, `-96` frame, `stmw r30, 88(r1)`).
- `sched2` still schedules `BB11` (`... y, c0`) and `BB12` (`M12, M13, ...`) separately, emitting `fmuls c0` before `lfs M12`.

Why it cannot reach 165/165 for `fn_8018f2d0`:
1. `local_alloc` runs before `global_alloc`: any pseudo live across `BB11 -> BB12` (`y`, `zero`, `c0`) is ignored by `local_alloc`, which assigns `f0` and `f13` to `BB12`'s locals first (leaving `f10, f9, f8` for `global_alloc`).
2. `reload_cse_regs` runs before `flow2` (while `450` still targets `code_label 455`), so it clears its register-value table at `code_label 455`. Even with `y2` reloaded locally in `BB12` (`y2_q0_xw_qz`), `x = w[-2]` and `z = q[1]` become `lfs` instead of deleted / `fmr f0, f13`.

This lever may still be useful on another unit where a combine block or post-reload sched2 split is needed and no `reload_cse_regs` stack-forwarding needs to cross the split.

### C. `b0` reused for `M[2][0]` + barrier on `c0`

Adding `do {} while (0);` before `c0` or wrapping `do { c0 = b0 * y; } while (0);`
with `b0 = out->M[2][0];` placed before `f11` *does* resolve the combine
contradiction: `c0` stays unfolded and acts as a hard `sched1`/`sched2` barrier
(`YZEX_w_do_c0_R17` emits `fmuls f7,f7,f0` right after `fmr f0,f1`, then `M12`,
`M13`, ...). However:
- `b0` (`r174`) is `set 2 times; dies in 2 places`, so `local_alloc` skips it and `global_alloc` gives it `preferences: <c0's reg>` (e.g. `f7` in `d_r17`, `f12` in `d_m20eb`).
- `c0` (`r184`) has priority `3333` (`[14, 29)`) and loses to `M12` (`12000`), `M13` (`10909`), `M11` (`12000`), `M00` (`9230`), landing in `f7` instead of `f10`.
- Nesting `do { c0 = b0 * y; } while (0);` 1–12 deep raises `c0` from 4 to 16 weighted refs (`d1`: 5, `d4`: 8, `d12`: 16). At `d8` (`c8_x0_b1_0_b2_0`, 139/165), `b0`, `c0`, and `M20` **all** share `f12` (`lfs f12,16(r31)` -> `fmuls f12,f12,f0` -> `lfs f12,32(r31)`), proving the `do {} while (0)` weighting lever pushes `c0` up to `M10`/`M20`'s register (`d12` pushes `c0` all the way to `f13` and grows to 664 B).
- Why `c8_x0_b1_0_b2_0` got `f12` instead of retail `f10` (confirmed by `d_c8/x.i.lreg` + `d_c8/x.i.greg` + 340-variant `M11` sweep):
  - `d_c8` `sim2` priorities: `y` (`40000` -> `f0`), `x` (`12500` -> `f13`), `c0` (`12000` -> `f12`, qty tie over `M12`), `M12` (`12000` -> `f11`), `M01` (`12000` -> `f10`), `M13` (`10909` -> `f9`), `M00` (`10000` -> `f8`), `M11` (`9230`, `[18, 31)` -> `f7`), `M02`/`M03` (`7058` -> `f5`/`f4`).
  - `;; 174 conflicts: ... 32 33 36 37 39 40 41 42 45` (`f12`/`44` free, `f10`/`42` blocked by `M01`), `;; 174 preferences: 44`.
  - Without a barrier after `f11`, `sched1` always issues `M11` (`b1`) early (slot 15, ahead of `M00`/`M01`/`M02`/`M03`), giving `M11` span `[18, 31)` (`pri = 9230`, below `c0`, `M12`, `M01`, `M13`, `M00`) so it lands in `f7` and dies before `M20`.
  - Putting a barrier after `f11` to keep `M11` late (`b1_empty_after_f11_d8`) pushes `x` (`w[-2]`) into `f10` instead of `f13`, preventing `reload_cse_regs` from deleting `lfs f10,72(r1)` (`664/660 B`).
  - Best `b0_m20` + barrier score across **2,287** variants: **140/165** (`v_b3_b`, empty `do {} while (0);` before `b3`).

## Next angle (if revisited)

Two complementary 163/165 sources now exist:
- `v163` (`src/game/fn_8018f2d0.cpp`): exact registers on all 165 insns, `lfs f9`/`fmuls f10` swap at `+0x1ec`.
- `b0_m13` (`b0` reused for `M13`): exact instruction order on all 165 insns, `b0` is `f8` instead of `f10` at `+0x1d4` and `+0x1ec`.

The `b0_m20` + `do { c0 = b0 * y; } while (0);` form is the only tested pure-C++98
shape that legally allows `M10`, `c0`, and `M20` to all be `f10` while keeping
`c0` unfolded and a `sched2` barrier. What remains open in that form is pushing
`c0` (`r184`) into `f10` and `M12, M13, M00, M11` into `f9, f8, f11, f12` inside
`local_alloc` (for example by weighting `c0` and `f11` together with a matching
`x` vanishing-load position, without altering the `sched2` order).

## 2026-12-18 attempt log (late session)
- ~587 further variants swept (c0/M00 order + barrier, b1/m00/x/c0 do-while weights, b0_m12/m13/m20 reuse, flow2 BB-split). None beat 163/165.
- Structural limit: sched2 prio(M12 lfs)=12 > prio(c0 fmuls)=10; b0 reuse fixes order but splits f8/f10 allocation.
- Untested: vanishing sched1 insn / unused-arg forwarding (playbook 2.8/2.9).
- Status: src/game/fn_8018f2d0.cpp stays at 163/165, NonMatching.
