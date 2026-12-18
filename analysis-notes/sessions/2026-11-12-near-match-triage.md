# Near-match triage — 2026-11-12

Session outcome: one unit matched (`fn_8019cd28`, see
`fn_8019cd28-match-2026-11-12.md`), plus a set of near-matches triaged and
documented below. All statuses are `verify_unit.py` candidate/retail
(instructions and bytes), measured against the current tree.

## Permuter method: sessions must compile as C, not C++

The `tools/decomp-permuter` sessions for these units were originally built by
copying the C++ unit source. In C++ mode every symbol is mangled
(`_Z...`), so the permuter's symbol-aware diff reports the mangled names as
mismatches and scores explode into the thousands. The search then spends its
budget on noise and never converges.

Working recipe:

- `base.c` must be **C89-compatible**: all declarations hoisted to the top of
  the block (no `for (int i...)`, no mid-block declarations).
- `compile.sh` must pass `-x c` so `ngccc.exe` runs the C front end and emits
  unmangled symbols matching the retail object.
- With this setup the base score becomes meaningful (e.g. `fn_8019b7d4`
  base ≈ 100-ish, `fn_801ade40` base 495) and outputs are portable back to
  the C++ unit.

The session directories live under `tools/decomp-permuter/nonmatchings/` and
are gitignored; treat them as disposable.

## Unit status

| Unit | Cand/retail insns | Cand/retail bytes | Class | Best lead |
| --- | ---: | ---: | --- | --- |
| `fn_8019ba54` | 41/44 | 164/176 | bool-idiom (cror materialisation) | retail materialises `!(lenSq < lbl)` |
| `fn_80196f8c` | 38/41 | 152/164 | frame-size + branchy conditional load | retail reuses one reg for the load/zero arm |
| `fn_8019b7d4` | 17/26 | 104/104 | store scheduling | permuter score 10 candidate |
| `fn_80196b10` | 30/31 | 120/124 | register-matrix (`mr` copy) | extra pointer `mr` before null-checked load |
| `fn_801ade40` | 18/28 | — | constant-load order | permuter score 230 vs base 495 |
| `fn_801a7a48` | 37/35 | 148/140 | frame-size + FPR rotation | retail uses `bge`, candidate `cror`/`bso` |

## `fn_8019ba54` — negated float comparison materialisation

Retail materialises the predicate instead of branching directly:

```
fcmpu cr7, f1, f12
cror  cr7un, cr7eq, cr7gt     ; !(f1 < f12), unordered-inclusive
mfcr  r9
clrlwi r9, r9, 31
cmpwi r9, 0
beq   ...
```

Our source already writes `if (!(lengthSquared < lbl))`, but GCC 2.95 folds
`!(a < b)` to the direct `fcmpu; bge` form in this context (41 insns vs 44).
Named `bool`/`int` temporaries, ternary, and explicit if/else diamonds
(forms A–L) all failed to reproduce the `cror/mfcr/clrlwi/cmpwi` chain;
the diamond variants (K/L) overshot to 45 insns. This is the same
materialisation family as `fn_801a7d10` and `fn_8019cd28`, but the source
shape that forces the `mfcr` here is still unknown. Treat as an open
bool-idiom class, not a compiler wall.

## `fn_80196f8c` — branchy conditional load plus frame

Retail frame is `0x30`, candidate `0x20` (16 B of retail stack the source
never references), and retail performs each null-checked fetch as a branchy
load with a reused destination register:

```
cmpwi r9, 0
beq   .L_zero
lwz   r9, 0x8(r9)
b     .L_merge
.L_zero:
li    r9, 0
.L_merge:
stfs  f31, 0x8(r9)
```

Candidate collapses this to `li r11,0 / cmpwi / beq / lwz r11,8(r9)` and
schedules the stores differently. Explicit `if/else` variants stayed at 38
insns; collapsing to a single reused local dropped to 35; wrapping the fetch
in a helper prevented inlining. The 3-instruction gap and the +0x10 frame are
linked: retail keeps a live temporary that also forces the larger frame.

## `fn_8019b7d4` — store-scheduling tie (best permuter lead)

Candidate and retail are both 104 B / 26 insns; only ordering differs
(17/26 match, 9 mismatches). Manual permutations reached 7 mismatches
(p3/p13/p16/p17). The permuter produced a score-10 candidate at
`tools/decomp-permuter/nonmatchings/fn_8019b7d4/output-10-1/source.c`:

- It turns the three sequential `+0x268/+0x26C/+0x270` zero stores into a
  chained assignment `*(+0x270) = (*(+0x268) = 0)` and moves
  `initialValue = 0` after the `+0x260` store.
- It also declares `fn_80252578` returning `unsigned short` (a permuter
  artifact; the retail call ignores the result, so this should be dropped
  when porting).

This is unverified and **not** promoted. Port to C++, drop the return-type
change, and run `verify_unit.py` before considering it.

## `fn_80196b10` — missing pointer `mr`

30/31 insns (120/124 B). Retail copies the `Sub*` pointer to a second
register before the null-checked `val` load; our candidate coalesces the copy.
Helper wrappers, parameter-type variants (`void*` / `char*` / `const`),
ternary forms, and two-arm forms all still coalesce. Same class as
`fn_801ad12c`/`fn_801ad038` (single missing list/pointer `mr`).

## `fn_801ade40` — constant-load order

18/28 matched; the remaining difference is the order in which the `0x2d0`
float store and the `lbl_8028116C` constant load are scheduled. Manual
variants A–J were unchanged at 10 mismatches. The permuter's best candidate
(`output-230-1`, score 230 vs base 495) hoists the `0x2d0` store above the
vtable setup and reuses `f1` for the second constant. Unverified.

## `fn_801a7a48` — frame size and FPR rotation

Candidate 37/35 insns, 148/140 B. Retail frame `0x30`, candidate `0x20`;
retail keeps the first time in `f30` and the second in `f31` while the
candidate swaps them. Retail branches directly (`fcmpu; bge`) whereas the
candidate emits the negated-comparison materialisation
(`fcmpu; cror un,eq,gt; bso`) because the source writes
`if (!(firstTime >= lbl))`. **Concrete lead:** rewrite both guards as
`if (firstTime < lbl_802801D4)` and `if (secondTime < lbl_802801D4)`; that
should remove the `cror`/`bso` pair. The +8 B frame and the `f30`/`f31`
rotation remain open. Permuter best stayed at the base score (30, 15
mismatches) in C mode.

## Next steps if work resumes

1. Port `fn_8019b7d4/output-10-1` to C++, drop the `unsigned short` return
   type, and verify.
2. Try the `if (firstTime < lbl)` rewrite on `fn_801a7a48`.
3. Re-open `fn_8019ba54` only with a new source-shape hypothesis for the
   `mfcr/clrlwi` materialisation; the direct-comparison space is exhausted.
