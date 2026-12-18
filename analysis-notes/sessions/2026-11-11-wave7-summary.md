# Matching Wave 7 summary — 2026-11-11

Five token-limited agents worked 30 leaf units at `total_code <= 200`. Base
commit `d6538bb` (post frame-size closure).

## Result

| Metric | Wave 7 start | Wave 7 end |
| --- | ---: | ---: |
| Complete units | 1,167 | **1,173** |
| Matched functions | 1,734 | **1,740** |
| Matched code bytes | 139,740 | **140,480** |
| Matched code | 5.73% | **5.76%** |
| Byte-complete code | 104,188 | **104,928** |

Six units and six functions recovered — the lowest yield of any wave (20%).
The retail DOL SHA-1 verifies.

| Batch | Matched | Units |
| --- | ---: | --- |
| W7-A | 0 | — |
| W7-B | 2 | `fn_801b4ed4`, `bosses_csumo2` |
| W7-C | 2 | `fn_80196b8c`, `fn_801a51d8` |
| W7-D | 2 | `fn_801b3564`, `fn_801b3a50` |
| W7-E | 0 | — |

Neither W7-A nor W7-E produced a match. No symbol renames were needed.

## Blocked distribution (24 units)

| Class | Count |
| --- | ---: |
| Register matrix / store order / block placement (class 4) | 12 |
| Frame size, +8 dead slot (class 3) | 6 |
| Named constant pool (class 2) | 2 |
| Bool-conversion idiom (`li/andi/bne/li` vs `rlwinm`; `cror/bns` vs `ble`) | 2 |
| Virtual dispatch through unrecovered vtable (`self+0x260`) | 1 |
| Near-match, one extra addressing instruction (`fn_80197a34`) | 1 |

The stop-on-sight directive worked as intended: 20 of the 24 blocked units were
closed without spending an experiment. That is why the wave finished cheaply
despite the low yield.

## New observation — bool-conversion idiom

`cgamematerial_apply2` (retail `li/andi/bne/li` vs our `rlwinm`) and
`fn_80197ef4` (retail `cror/bns` vs our `ble`) are a small, distinct class:
retail materialises a bool through a branch, we fold to a bit operation. This
is the mirror image of the excluded redundant-`mr` class and only two units are
known, so it does not justify a probe.

## Why the yield fell

Wave 5 33%, Wave 6 30%, Wave 7 20%. The declining rate is the expected
consequence of exhausting units that were "close" and now consuming units that
are one codegen tie away. The `<=200` pool still holds ~164 units, so volume is
not the constraint — recoverability is.

## Wave 8 recommendation

Stop mining pure leaves for a wave and rebalance:

1. **Mine the 20–60% fuzzy band (26 units).** It has not been touched since the
   `>=60` sweep in Wave 4. These units already have partial source; the
   remaining gap is usually a small structural error, not a codegen tie.
   Candidates: `fn_8019331c` (54%), `fn_80167510` (50%), `player_target_search`
   (49%), `player_glide_landing` (55%).
2. **One batch on multi-function units.** They convert the same effort into
   several matched functions and more bytes per complete unit.
3. Keep all six closed classes on stop-on-sight.
4. Do not probe the bool-conversion idiom — two known units is below the
   threshold that justified the constant-pool and frame-size probes.
