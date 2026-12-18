# Matching Wave 12 summary — 2026-11-11

Five agents worked zero-match fresh stubs at `<= 200 B`. Base commit `e4ea065`.

## Result

| Metric | Wave 12 start | Wave 12 end |
| --- | ---: | ---: |
| Complete units | 1,197 | **1,202** |
| Matched functions | 1,764 | **1,769** |
| Matched code bytes | 144,040 | **144,924** |
| Matched code | 5.90% | **5.94%** |
| Byte-complete code | 108,488 | **109,372** |

Five units and five functions recovered (17%).

| Batch | Matched | Units |
| --- | ---: | --- |
| W12-A | 3 | `fn_801b5234`, `fn_801b5380`, `fn_801bcea8` |
| W12-B | 0 | — |
| W12-C | 1 | `fn_801b4d1c` |
| W12-D | 1 | `fn_80166fb8` |
| W12-E | 0 | — |

No symbol renames were required.

## The class-2 pre-filter was withdrawn

It was over-fit twice:

1. The narrow pattern (`lbl_8027F*` / `lbl_80280*`) missed four class-2 units
   in W12-B, which used `lbl_8027CD*` and `lbl_802A*`.
2. The broad rule ("references any float/double `lbl_` and owns no `.rodata`")
   flagged 34 of 39 candidates — including `fn_801b5234` and `fn_801b5380`,
   **both of which matched**.

A named float reference is normal and matchable whenever the source declares
the `extern`; the compiler emits the same `lis`/`lfs` pair. Class 2 is narrower:
it is the case where the *compiler generates* the constant. The two look
identical in the retail relocation table, so the class cannot be filtered at
selection time. Batch-level class-2 losses are an accepted cost.

## Blocker distribution (25 units)

| Class | Count |
| --- | ---: |
| Register matrix / store order / block placement (4) | 11 |
| Frame size (3) | 9 |
| Bool materialisation (6) | 3 |
| Named constant pool (2) | 4 |
| One-off structural (switch lowering, `radian3` copy) | 2 |

Frame size is now the largest single closed class: nine more correct-body
reconstructions parked this wave.

## Pool status

| Region | Remaining zero-match single-function units |
| --- | ---: |
| `<= 200 B` | **15** |
| `<= 300 B` | **114** |

The `<= 200 B` pool is effectively drained. Wave 13 should widen to 300 B,
which restores a pool of ~114 — enough for three waves at recent yields.

## Wave 13 recommendation

1. Widen to `total_code <= 300 B`, still selection by matched-instruction count.
2. Keep all six closed classes on stop-on-sight.
3. Drop the class-2 pre-filter; it cannot work and it nearly cost two matches.
4. Expected yield 15–27% based on Waves 9–12.
