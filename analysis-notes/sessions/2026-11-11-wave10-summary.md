# Matching Wave 10 summary — 2026-11-11

Five agents continued the zero-match fresh-stub selection that produced Wave 9's
30% yield. Base commit `a704af7`.

## Result

| Metric | Wave 10 start | Wave 10 end |
| --- | ---: | ---: |
| Complete units | 1,184 | **1,189** |
| Matched functions | 1,751 | **1,756** |
| Matched code bytes | 142,100 | **142,804** |
| Matched code | 5.82% | **5.85%** |
| Byte-complete code | 106,548 | **107,252** |

Five units and five functions recovered (17%).

| Batch | Matched | Units |
| --- | ---: | --- |
| W10-A | 0 | — |
| W10-B | 2 | `fn_801a65bc`, `fn_801a6648` |
| W10-C | 0 | — |
| W10-D | 3 | `fn_801b0244`, `fn_801bd184`, `cinitialpositionbackdrop_updateposition` |
| W10-E | 0 | — |

One symbol rename was required:
`CInitialPositionBackDrop::UpdatePosition` → `UpdatePosition` (`0x801AA578`);
ProDG silently emits no object for the `::` alias.

## The frame class is now the dominant loss

**15 of the 25 blocked units this wave** had a correct body and were stopped
solely by the +8 frame delta:

| Batch | Units |
| --- | --- |
| W10-A | `fn_801a49bc`, `fn_801a4a48` |
| W10-B | `fn_801a6930`, `fn_801a8928`, `fn_801a89b4`, `fn_801a9d58` |
| W10-C | `fn_801a9de4`, `fn_801a9e70`, `fn_801a9efc`, `fn_801aa060`, `fn_801aa0ec` |
| W10-E | `fn_801a4778`, `fn_801a4814`, `fn_801a6080`, `fn_801a6110` |

Zero-match units were reconstructed to 20–34 of 35 instructions, then blocked.

### New structural signal

Two **consecutive address runs** show the identical delta:

- `fn_801a9de4` → `fn_801aa0ec`: five in a row, all 34/35, retail frame = ours
  + 8 (`32` vs `24`), same saved set `r30/r31/f31`.
- `fn_801a4778` → `fn_801a6110`: four in a row, all 20/36, retail `32` vs
  ours `24`.

The original probe tested a single unit and produced a global counter-example
(106 `Matching` units use 24-byte frames). It did not test whether the delta
tracks an address region. Two consecutive runs of same-delta functions is
evidence that it might.

## Correction — the `fmadds` lead was wrong

W10-A reported `fn_801a4058` as an `fmadds`-vs-`fmuls` fusion difference.
Filtering the object diff for `fmadd`/`fmuls`/`fadd`/`fsub` returns **zero
differences**; the real gap is load ordering and register choice. No
floating-point-contraction class exists.

## Proposal for the frame class

If you want to revisit it, the experiment is cluster-level, not source-level:

1. Check whether any `Matching` unit sits *inside* the two address runs. If
   units inside the run match at 24-byte frames, the delta is per-function and
   the class stays closed.
2. If none do, compare the retail `.comment`/build provenance and object
   alignment across the run against a neighbouring region that matches.
3. A single decisive check is cheap: the runs are contiguous address ranges, so
   either every function in them carries the delta or the cause is per-unit.

Payoff if solved: **15 units and roughly 15 functions** from this wave alone,
plus ~10 from Wave 9 — about 2 KB of matched code, with no further
reconstruction work needed.

## Wave 11 recommendation

1. Continue the zero-match pool: 75 units remain at `<= 200 B`.
2. Expect 15–30%; the class-4 wall absorbs most near-misses.
3. Keep all six closed classes on stop-on-sight.
4. Decide on the frame probe before Wave 11 starts, since it determines whether
   ~25 already-reconstructed functions can be promoted.
