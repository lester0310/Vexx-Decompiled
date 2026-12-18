# Matching Wave 11 summary — 2026-11-11

Five agents continued the zero-match fresh-stub selection. Base commit
`935e223` plus the frame regional investigation.

## Result

| Metric | Wave 11 start | Wave 11 end |
| --- | ---: | ---: |
| Complete units | 1,189 | **1,197** |
| Matched functions | 1,756 | **1,764** |
| Matched code bytes | 142,804 | **144,040** |
| Matched code | 5.85% | **5.90%** |
| Byte-complete code | 107,252 | **108,488** |

Eight units and eight functions recovered (27%).

| Batch | Matched | Units |
| --- | ---: | --- |
| W11-A | 3 | `fn_801b0930`, `fn_801b4e40`, `fn_8015c440` |
| W11-B | 1 | `fn_801ac874` |
| W11-C | 2 | `fn_801b0720`, `player_power_gauge` |
| W11-D | 2 | `fn_801bd0ac`, `fn_801b09f0` |
| W11-E | 0 | — |

No symbol renames were required.

## Frame class disproved regionally, then confirmed per-function

The pre-wave investigation checked every `.text` range in `splits.txt`:

- `0x801A4778`–`0x801A6110`: 73 units, **63 `Matching`**, interleaved with the
  blocked ones address by address.
- `0x801A9DE4`–`0x801AA0EC`: 6 units, **2 `Matching` inside the cluster**
  (`fn_801a9f88`, `fn_801a9ff4`).

A region cannot produce that pattern. The +8 delta is per-function and the
class stays closed.

## Blocker distribution (22 units)

| Class | Count |
| --- | ---: |
| Register matrix / store order / block placement (4) | 11 |
| Named constant pool (2) | 7 |
| Frame size (3) | 4 |
| Bool materialisation (6) | 2 |
| ProDG silent exit (5) | 1 |

W11-E is the notable case: **all six of its units were class 2**, and the agent
correctly stopped without writing source (`git status` showed only
`RESULTS.md`). No budget was wasted, but the batch produced no information
beyond confirming a pre-detectable class.

## Class-2 pre-filter validated

A scan of each candidate's retail object for `lbl_8027F*` / `lbl_80280*`
references flags units that cannot verify regardless of source. On the
remaining pool it catches **6 of 63** candidates. Cheap, free, and it prevents
another all-class-2 batch.

## Wave 12 recommendation

1. Apply the class-2 pre-filter at selection time; the pool is 45 units, 39
   after filtering.
2. Continue zero-match fresh stubs at `<= 200 B`; 39 candidates is one full
   wave plus a reserve.
3. After that the `<= 200 B` zero-match pool is exhausted — widen to 300 B
   (adds roughly 40 units) rather than revisiting blocked classes.
4. Keep all six closed classes on stop-on-sight.
