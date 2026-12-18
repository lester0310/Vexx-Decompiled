# Matching Wave 9 summary — 2026-11-11

Five agents recovered **fresh stubs only**: every assigned unit matched zero
instructions at the start of the wave. Selection used matched-instruction
count, not fuzzy percent. Base commit `b192c68`.

## Result

| Metric | Wave 9 start | Wave 9 end |
| --- | ---: | ---: |
| Complete units | 1,175 | **1,184** |
| Matched functions | 1,742 | **1,751** |
| Matched code bytes | 140,904 | **142,100** |
| Matched code | 5.77% | **5.82%** |
| Byte-complete code | 105,352 | **106,548** |

Nine units and nine functions recovered — 30%, the best since Wave 6 and the
best of the last four waves.

| Batch | Matched | Units |
| --- | ---: | --- |
| W9-A | 1 | `fn_80194af0` |
| W9-B | 3 | `fn_801a4f20`, `fn_801a5ec8`, `fn_801a90c8` |
| W9-C | 5 | `fn_801a914c`, `fn_801aa178`, `fn_801aa1fc`, `fn_801634c0`, `fn_80194a64` |
| W9-D | 0 | — |
| W9-E | 0 | — |

## Selection method validated

The wave was designed to test one hypothesis: **matched-instruction count
predicts recoverability, fuzzy percent does not.** Comparing the last three
waves on that basis:

| Wave | Selection signal | Yield |
| --- | --- | ---: |
| 7 | fuzzy < 20%, `<= 200 B` leaves | 6/30 (20%) |
| 8 | fuzzy 20–60% "partial sources" | 2/30 (7%) |
| 9 | **zero matched instructions, fresh stubs** | **9/30 (30%)** |

Wave 8's band contained units that scored 30% fuzzy with zero matched
instructions (`smem`: 0/354). Wave 9 selected on the opposite property and
roughly quadrupled Wave 8's yield.

## Blocker profile — reconstruction is no longer the bottleneck

Across the 21 blocked units, the dominant pattern is a correct body stopped by
allocation:

| Unit | Matched | Blocker |
| --- | --- | --- |
| `fn_80196dec` | 34/35 | `f1`/`f2` swap + store order |
| `fn_80198a50` | 34/35 | constant in `r29` vs scratch register |
| `fn_80198f18` | 32/33 | `vector3` copy, one instruction |
| `fn_801b3d4c` | 33/34 | `f13` vs `f31` |
| `fn_801b36a0` | 31/33 | `lfs` pair order |
| `fn_80199e7c` | 33/34 | `lis` ordering + missing shadow `mr` |

Ten units reached 30+/34 instructions and were stopped by closed classes —
mostly frame +8 (class 3) and register matrix (class 4). This confirms the
reconstruction work is correct and the wall is compiler allocation, not
understanding.

## New toolchain case

`fn_801B37B8`: ProDG **silently emits no object** for an asm label named
`CCreature::SetMode`. Same family as the `<` label crash, but a different
trigger — the class is wider than "labels containing `<`". Class 5 now reads:
"labels whose names ProDG refuses to emit (angle brackets, and `CCreature::SetMode`)".

## Wave 10 recommendation

1. **Continue the zero-match fresh-stub pool.** 105 units remain at
   `<= 200 B`, so three more waves are available at this yield.
2. Keep all six closed classes on stop-on-sight; they account for 20 of 21
   blocked units.
3. Do not re-mine fuzzy bands, do not retry allocation-blocked units, and do
   not queue the platform suites.
4. Widening the size cap to 300 B would add ~40 more zero-match units once the
   current pool is drawn down.
