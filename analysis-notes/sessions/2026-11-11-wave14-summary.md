# Matching Wave 14 summary — 2026-11-11

Second wave at the `<= 300 B` band. Base commit `c9c6a94`.

## Result

| Metric | Wave 14 start | Wave 14 end |
| --- | ---: | ---: |
| Complete units | 1,208 | **1,213** |
| Matched functions | 1,775 | **1,780** |
| Matched code bytes | 146,140 | **147,288** |
| Matched code | 5.99% | **6.04%** |
| Byte-complete code | 110,588 | **111,736** |

Five units and five functions recovered (17%). The wave crossed **6% matched
code** for the first time.

| Batch | Matched | Units |
| --- | ---: | --- |
| W14-A | 1 | `fn_801b6234` |
| W14-B | 2 | `fn_801704b4`, `fn_80194f38` |
| W14-C | 1 | `fn_8018f064` |
| W14-D | 0 | — |
| W14-E | 1 | `player_carry_attach` |

## Blocker distribution (25 units)

| Class | Count |
| --- | ---: |
| Register matrix / store order / block placement (4) | 11 |
| Frame size (3) | 6 |
| Bool materialisation (6) | 4 |
| ProDG label failure (5) | 3 |
| Other structural | 1 |

### Class 5 is growing and increasingly costly

Three units this wave failed on ProDG refusing to emit an object for a label:

- `player_invuln_timer` — `CWallClimber::Position` (`::` label)
- `fn_801ad038` — `CBlendedCamera::NormalizedScreenCoordinates`
- `fn_8018f564` — a `<`-containing mangled callee, at **57/61 instructions**

These are correct reconstructions blocked by an assembler limitation, not by
compiler allocation. The class now costs ~4 units per two waves and cannot be
worked around in source.

## Corrected rules held up

The Wave 13 corrections were applied by all five batches:

- No false class-2 verdicts this wave; every named-constant case was diagnosed
  after a build.
- No linkage/rename breakages; `extern "C"` used where needed.

## Pool status

| Region | Remaining |
| --- | ---: |
| `<= 300 B` | ~54 |

Two more waves at this width.

## Trajectory for the options evaluation

| Wave | Yield |
| --- | ---: |
| 9 | 30% |
| 10 | 17% |
| 11 | 27% |
| 12 | 17% |
| 13 | 20% |
| 14 | 17% |

Mean ≈ 21%. Reconstructed-but-unpromotable is now roughly **50 functions**,
split frame (~22), register matrix (~18), bool (~7), class 5 (~4).

## Wave 15 recommendation

1. Continue `<= 300 B`; ~54 units remain.
2. Keep the corrected class-2 and linkage rules in the brief.
3. Consider, before Wave 16, whether the ~50 parked functions justify the
   alternative strategies (documented partial credit, or a matching compiler
   build) rather than continuing at ~20% indefinitely.
