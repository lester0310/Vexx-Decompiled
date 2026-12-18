# fn_801ae968 initialization scheduling — 2026-12-10

The saved [55/72 candidate](../../runs/sessions-work/near-match-open/fn_801ae968/best_55of72.cpp) reproduced under stock ProDG. Selective volatile access and statement-order changes produced a new [60/72 candidate](../../runs/sessions-work/near-match-open/fn_801ae968/best_60of72.cpp). Both objects are 288 bytes. The unit remains `NonMatching`, and the current DOL still matches retail byte for byte.

| Stock probe | Match | First mismatch |
| --- | --- | --- |
| Saved candidate | 55/72 | `0x40` |
| Selective volatile float accesses and mixed field addressing | 58/72 | `0x44` |
| Same approach with the final zero stores grouped in retail order | 60/72 | `0x44` |

## Remaining schedule

Retail sets up the constant addresses in order `514`, `51C`, `518`, then reads the values in order `514`, `518`, `51C`. The 60/72 candidate sets up `514` at the right offset but reads `518` first. The register assignments for all three float loads consequently differ from retail.

The byte-flag store issues just before the stack argument address setup. Retail issues it just after. The remaining float stores differ at `0x78`, `0x80`, `0x88`, and `0x8C`. The candidate places the stack store for the first fill value at `0xAC`, where retail places the last integer zero store. Seven of the eight trailing zero stores match at `0x90–0xA8`, and the four fill calls and epilogue still match.

Sweeps in this pass varied volatile load and store sites, constant address placement across the base constructor call, typed versus byte-offset stores, and initialization order. Inline initialization helpers, grouped fill arguments, and empty loop boundaries did not beat the 60/72 candidate. Literal-pool trials also fell short. A C++ permuter pass reported lower heuristic scores for some variants, but they scored below 60/72 on the strict relocation-aware check.

## Second pass from 60/72

The saved candidate reproduced at 60/72. Strict verification reports differences at `0x44`, `0x48`, `0x4C`, `0x50`, `0x58`, `0x68`, `0x6C`, `0x78`, `0x80`, `0x88`, `0x8C`, and `0xAC`.

| Probe | Result |
| --- | --- |
| Native C++ allocation with a trivial `0x5D8` storage type | 55/72 after remapping the allocator relocation in the scratch object |
| Explicit address-taken pointer for the stack fill value | 60/72 with the same twelve mismatches |
| Ordinary stack store for the first fill value | 60/72 |
| Volatile `514` load before the `518` and `51C` loads | 59/72. The three value reads follow retail order, but the address setup and FPR assignment still differ. |

The native allocation experiment follows [the `fn_8019ec60` allocation fix](../fn_8019ec60/2026-11-18-focused-promotion.md). Its alias information changed the schedule but did not improve the score. Moving the flag, vtable and float assignments into the first fill call's argument expressions, and moving initialization into an inline constructor, did not beat 60/72. The dead-reassignment pattern from [the queue promotions](../../sessions/2026-12-08-near-match-queue-promotions.md) also failed to improve the two uses of `518`. Sweeps over individual address and value declarations, volatile qualifiers, and the independent store order did not find an exact schedule.
