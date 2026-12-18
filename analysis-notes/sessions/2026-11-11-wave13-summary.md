# Matching Wave 13 summary — 2026-11-11

First wave at the widened `total_code <= 300 B` band, plus a corrective retry
batch. Base commit `008249b`.

## Result

| Metric | Wave 13 start | Wave 13 end |
| --- | ---: | ---: |
| Complete units | 1,202 | **1,208** |
| Matched functions | 1,769 | **1,775** |
| Matched code bytes | 144,924 | **146,140** |
| Matched code | 5.94% | **5.99%** |
| Byte-complete code | 109,372 | **110,588** |

Six units and six functions recovered (20%).

| Batch | Matched | Units |
| --- | ---: | --- |
| W13-A | 0 | — |
| W13-B | 2 | `fn_8015a730`, `fn_801b0108` |
| W13-C | 3 | `fn_801b392c`, `player_carry_release`, `fn_801b59ac` |
| W13-D | 0 | — (six units wrongly abandoned; see below) |
| W13-E | 0 | — |
| W13-F | 1 | `fn_801b77a0` |

## The class-2 false positive and its correction

W13-D abandoned all six units on sight after seeing named-constant loads.
Direct inspection showed the pattern was a plain source-level constant:

```
lis  r9, lbl_8027CEC0
lfs  f0, 0(r9)
```

That is reproducible from source with `extern const float lbl_8027CEC0;`. The
six units were re-run in W13-F with a corrected rule: **class 2 requires a
build showing our object emit a local `.rodata` literal where retail loads the
named symbol.** Result: one match (`fn_801b77a0`), four blocked on real classes,
one on a frame delta. The correction recovered a unit that would otherwise have
been lost.

W13-A's two class-2 verdicts *are* genuine — after building, the compiler
emitted `.LC0`-style literals for u32→double and int→float magic constants.

## Linkage lesson

`fn_8015a730` and `fn_801b0108` emit mangled C++ names when written with
parameters. Renaming `symbols.txt` broke their callers (`L0039: undefined
fn_8015A730`); the correct fix is `extern "C"` on the definition. Rule: if any
other unit calls the function, fix the definition's linkage; only rename when
nothing else references it.

## Frame class restated

`fn_801a34c4`/`fn_801a359c` show a 24-byte frame delta, not 8. The class is
therefore restated as: **retail frame larger with an identical body and the
same saved register set, regardless of delta size.** The +8 was the observed
sample size, not a rule.

## Blocker distribution (24 units + 5 retry blocks)

| Class | Count |
| --- | ---: |
| Frame size | 9 |
| Register matrix / store order / block placement | 10 |
| Named constant pool (verified) | 2 |
| Bool materialisation | 3 |

## Pool status

| Region | Remaining |
| --- | ---: |
| `<= 300 B` | ~100 |

Enough for three more waves at this yield.

## Wave 14 recommendation

1. Continue `<= 300 B` zero-match selection, 30 units.
2. Carry the corrected class-2 rule into the brief (build before diagnosing).
3. Keep all closed classes on stop-on-sight.
4. Track "reconstructed but unpromotable" count for the options evaluation the
   user requested: it is now roughly 45 functions.
