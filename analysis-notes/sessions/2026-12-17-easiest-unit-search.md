# Easiest-unit search: fn_8018f2d0 and fn_8018afb4/fn_8018c828 (2026-12-17)

**Update:** `fn_8018afb4` and `fn_8018c828` were later promoted at 125/125 in `45d35bf`; see
[fn_8018afb4-match-2026-12-17.md](../units/fn_8018AFB4/2026-12-17-match.md). `fn_8018f2d0` is still open. It reached 163/165 later the same day; see [fn_8018f2d0-near-match-2026-12-17.md](../units/fn_8018F2D0/2026-12-17-near-match.md).
Neither unit was promoted in the first pass. This note records the ranking, the root causes found and every source family
tried, so the next attempt does not repeat them. Scripts and result tables are in
[`../work/easiest-unit-2026-12-17/`](../runs/sessions-work/easiest-unit-2026-12-17/).

## Ranking of NonMatching units

All 214 `NonMatching` game units in `configure.py` were built with ninja and checked with
`tools/verify_unit.py game/<unit> --all`. The full list is in `../work/easiest-unit-2026-12-17/nonmatching-verify-scores.txt`.

| Unit | Result | Shape of the residual |
| --- | --- | --- |
| `fn_8018f2d0` | 159/165 | Same size. Six instructions in the shear block |
| `fn_8018afb4`, `fn_8018c828` (twins) | 98/125 | Same size and **same instruction order**. Three FPR pairs are swapped, plus a `.rodata` ownership split |
| `fn_8015ddf8` | 65/119 | Same size |
| `bosses_cbasenormalyabu` | 190/253 | Same size |
| `fn_8015d670`, `fn_80167990`, `fn_8017e934`, `fn_8019dff0`, `fn_8019f818` | 1 instruction off in size | Large diffs. For example, `fn_8019dff0` has frame 568 vs 584 and different callee-saved registers |

The 2026-12-08 stock sweep table includes units that have since been promoted. Filter it against `configure.py` before you use it as a queue.

## fn_8018f2d0: 159/165

> Superseded: the unit is now at 163/165 with retail registers. The analysis below covers the 159 source. See [fn_8018f2d0-near-match-2026-12-17.md](../units/fn_8018F2D0/2026-12-17-near-match.md).

### Residual

* Retail loads `M[1][0]` into **f10**; ours uses f9.
* Retail loads `M[1][2]` (offset 24) before `M[1][3]` (28); ours has 28 first.
* Everything else in the 660-byte function matches.

### Root cause

The current source reuses `b0` for `M[1][2]` (`float c0 = b0 * y; b0 = out->M[1][2];`). This does two jobs:

1. **It blocks combine from folding `c0` into `f11`.** For `f11 = M00*x + c0`, combine tries the add's
   LOG_LINKS **earliest setter first**. flow.c builds the links during a backward scan, so the earliest
   setter ends up at the head of the list. `c0` (insn 457) precedes `M00*x` (478). Without a blocker, the
   result is `fmadds(M10, y, M00*x)` plus a separate `fmuls M00*x`, which scores 132/165. Retail keeps
   `fmuls c0` and folds `M00*x`. The reuse works because combine refuses to substitute `r174*y` once
   `r174` is set again between the two insns.
2. **It joins M10 and M12 into one pseudo (r174).** One pseudo means one hard register (f9). The
   pseudo-level anti-dependence on `c0` also delays the M12 load in sched1, so sched2's LUID tie-break
   issues M13 first.

Retail therefore needs a **different** way to keep `c0` as `fmuls` while M12 stays its own pseudo.

### Families tried (best score each)

| Family | Variants | Best |
| --- | ---: | ---: |
| Separate `b2 = M[1][2]`, no blocker (combine folds `c0`) | 6 | 132 |
| Blocker `y = q[0]` / `y = p->Y` / `y = offset.Y` / `do { y = p->Y; } while (0)`: cse folds the reload | 7 | 132 |
| Blocker `y = shear`: cse copy-propagates `shear` into later uses and the set dies | 3 | 132 |
| Copy lever `a0 = M00*x; b0 = c0; f11 = a0 + b0`: cse propagates the copy back | 1 | 132 |
| `a0 = M00*x` before `c0` (combine correct, schedule and allocation off) | 60+7 | 145 |
| Natural `f11 = M00*x + b0*y` with preload subsets and orders and column orders (`s1`–`s3`) | 2,624 | **153** |
| `b0` reused for `M[2][0]` (retail-consistent f10 chain) with positions and orders (`v7`, `s6`) | 485 | 144 |
| One variable for `y` then `z` (retail has both in f0); all `M1j*y` products first (`v9`, `s4`) | 306 | 139 |
| **Diagnostic only, not committable:** current RTL, separate `b2`, `asm("" : "+f"(c0))` blocker | 2 | 146 |

The asm diagnostic shows that retail is **not** "current RTL minus the reuse". Splitting the pseudo
with combine still blocked gives a different local-alloc result (M00 in f6, row 0 shifted down one
register). The 159 shape is a local optimum.

Allocator facts confirmed from `GC source code/.../local-alloc.c` and the dumps:

* `block_alloc` allocates quantities with suggestions first (`qty_sugg_compare`). The rest are ordered
  by `floor_log2(refs)*refs/(death-birth)` and then by qty number.
* In the natural family, M12 (`p183`, 4/10 = 8000) outranks M00 (`p188`, 4/12 = 6666) and takes f11.
  Retail has M00 in f11.

### Next ideas (untried)

* Natural family with block-edge wrappers. This is playbook row 170, which changes ref weights without
  a mid-block barrier. Only the start of the shear block is a block edge here.
* Read `x`/`y` and the stores to `offset` in a different order, or build `offset` with the `vector3`
  constructor. The current store order Y, Z, X is a hand tweak.

## fn_8018afb4 / fn_8018c828: 98/125 (resolved)

Resolved by forwarding the unused fourth parameter to the callee. See [fn_8018afb4-match-2026-12-17.md](../units/fn_8018AFB4/2026-12-17-match.md).
The allocator is local-alloc, not global (one basic block), so the global priorities below were the wrong model.

### Residual

The two functions are twins; one fix should promote both. dtk disassembly (`results/retail-disasm.txt`
vs `ours-disasm.txt`) shows **identical instruction order**, with three swapped FPR pairs:

| Value | Retail | Ours | Global priority (ours) |
| --- | --- | --- | --- |
| `B.ps[0]` (`0(r9)`) vs `B.ps[4]` (`0x20(r9)`) | f30 / f29 | f29 / f30 | p91 5/44 = 2272 vs p166 5/40 = 2500 |
| `A.ps[0]` (`0x148(r7)`) vs `B.ps[1]` (`0x8(r9)`) | f4 / f5 | f5 / f4 | p90 5/58 = 1724 vs p103 3/32 = 937 |
| `A.ps[6]` (`0x178(r7)`) vs zero constant | f27 / f28 | f28 / f27 | p207 2/14 (tied with the `madds0` result p201 → f28) vs p261 3/14 |

None of these are allocno-number ties. They are priority or preference results, so a fix has to change
live lengths or refs.

### `.rodata`

Retail loads `lbl_8027C428` (0.0f). The unit's split has only `.text`. The literal `0.0f` must stay:
an `extern const float` changes codegen to 472 bytes against 500. Promotion therefore also needs
`lbl_8027C428` ownership in the unit's split (playbook rows 119 and 150).

### Families tried

| Family | Variants | Best |
| --- | ---: | ---: |
| `MulAffinePS` as `r.ps[i] = ...` assignments (any order) | 5 | size 564 |
| Rows into locals, all pair orders × in-pair flips | 384 | 98 (forward order only) |
| `RotateVector` local order / no locals, named `vector3` temp, `A` reference, result local | 10 | 98 or size change |
| Hoisted `a.ps[k]` / `b.ps[k]` loads in 500 random orders (plus the retail load order) | 505 | 88 |
