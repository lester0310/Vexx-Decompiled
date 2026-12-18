# fn_8015f0bc promotion — 2026-12-10

`fn_8015f0bc` was promoted at **95/95** in `9bd5a98`. The saved [89/95 candidate](../../runs/sessions-work/near-match-open/fn_8015f0bc/best_89of95.cpp) was the starting point.

| Variant | Verified score |
| --- | --- |
| Saved candidate with separate inverse locals, volatile Y/Z stores and one named scale load | 89/95 |
| Both scale uses as literals with the scratch ownership split, volatile stores in Z/Y source order | 91/95 |
| Ordinary Y/Z member stores with the split and separate inverse locals | 90/95 |
| Ordinary Y/Z member stores with a shared inverse local and the split | **95/95** |

## Y/Z scheduling

Declare `inverseLength` once in the normalization block and assign it from `x_1oversqrt__Ff` in either path. Use ordinary member assignments in the fallback, in X/Y/Z source order, with X still written through the direct offset. The saved candidate schedules volatile Y before Z and uses `f1` as the Z result. With the shared inverse and ordinary stores, sched1 schedules the Z multiply before Y, and sched2 emits the retail sequence with the inverse still in `f1`.

| Offset | Saved candidate | Retail and promoted source |
| --- | --- | --- |
| `0xE0` | `fmuls f13,f30,f1` | `fmuls f12,f29,f1` |
| `0xE4` | `fmuls f1,f29,f1` | `fmuls f13,f30,f1` |
| `0xE8` | `stfs f13,4(r31)` | `stfs f12,8(r31)` |
| `0xEC` | `stfs f1,8(r31)` | `stfs f13,4(r31)` |

## Scale pool

Use `1000000.0f` for the fallback scale and all three arguments to the final scale call. ProDG emits one word, `49742400`. Assign `.rodata 0x802759DC–0x802759E0` to this unit. The strict verifier checks identical owned section bytes, then resolves the section-relative high and low relocations for both uses to the retail symbol `lbl_802759DC`.

## Gates

Stock ProDG build, strict `verify_unit.py game/fn_8015f0bc --all`, and `asmcheck.py game/fn_8015f0bc` passed at 95/95 and zero asm instructions. The linked DOL matched retail byte for byte and passed SHA-1 verification. The report and dashboard were regenerated.
