# Matching Wave 8 summary — 2026-11-11

Five agents worked the rebalanced selection: 26 units from the 20–60% fuzzy
band, the two closest blocked player units, and six multi-function units.
Base commit `01eaba8`.

## Result

| Metric | Wave 8 start | Wave 8 end |
| --- | ---: | ---: |
| Complete units | 1,173 | **1,175** |
| Matched functions | 1,740 | **1,742** |
| Matched code bytes | 140,480 | **140,904** |
| Matched code | 5.76% | **5.77%** |
| Byte-complete code | 104,928 | **105,352** |

Two units recovered:

| Batch | Unit | Instructions | Bytes |
| --- | --- | ---: | ---: |
| W8-B | `astani_line_wrap` | 34/34 | 136 |
| W8-D | `player_glide_roll` | 72/72 | 288 |

W8-A, W8-C, and W8-E produced no matches.

## Finding 1 — the fuzzy metric does not predict recoverability

The pivot was based on "20–60% fuzzy means partial source". That premise was
wrong:

| Unit | Fuzzy | Actually matched |
| --- | ---: | --- |
| `smem` | 31.6% | **0 / 354 instructions** |
| `collision_octree_unload` | 30.5% | **0 / 117** (empty stub) |
| `collision_octree_traverse` | 23.8% | **0 / 185** (empty stub) |
| `collision_part_ctor` | 22.2% | 2 / 89 |
| `player_target_search` | 48.6% | 93 / 94 |

ObjDiff's fuzzy percentage credits partial section and relocation similarity,
not recovered instructions. Two units at almost the same fuzzy score differ by
93 matched instructions. **Wave 9 must select on matched instruction count,
not fuzzy percent.** A cheap selector is available directly from
`verify_unit.py` output (`X/Y` per function).

## Finding 2 — register matrix is now the dominant blocker, and it is close

Seven units this wave are within one instruction of matching and stop at
class 4:

| Unit | Matched | Remaining difference |
| --- | --- | --- |
| `player_target_search` | 93/94 | prologue base register `r24` vs `r23` |
| `player_attack_air` | 44/45 | phys-pointer reload scheduling |
| `player_swim_surface` | 73/74 | store order / missing base `addi` |
| `player_cliff_climb_up` | 75/76 | `f30`/`f31` swap |
| `player_water_current` | 104/103 | `f30`/`f31` caching vs `r29`/`r30` reloads |
| `fn_8019508c` | 52/49 | `r30` holds `&angles` vs `&direction` |
| `player_angle_smoothing` | 1/2 fns | frame 0x30 vs 0x50, one instruction over |

This is materially different from the classes already closed: register
allocation in GCC 2.95 *is* source-sensitive (declaration order, temporary
lifetime, expression shape), so it has not been ruled out the way frame size
and constant pools were.

## Recommendation

**Probe the register-matrix class once, on `player_target_search` (93/94).**
A single-register prologue difference is the cleanest signal available:
- if declaration order or a temporary's lifetime flips `r24`/`r23`, the idiom
  is worth seven units immediately;
- if the difference survives two source-order experiments, close it like the
  others and stop spending waves on one-instruction gaps.

Keep all six closed classes on stop-on-sight. Do not re-mine the 20–60% band
using fuzzy; use matched-instruction counts instead. Do not queue the two
platform suites again — they are 20/31 and 105/112 stubs, not partials.
