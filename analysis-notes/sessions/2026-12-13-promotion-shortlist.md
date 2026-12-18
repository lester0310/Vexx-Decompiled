# Promotion shortlist

## December 14, 2026 · Next ten

**10 promotions, including 8 of the original 10.** See the [first pair](2026-12-14-timers-and-candidates.md) and [second pair](2026-12-14-player-slots-and-vector-test.md) for verification notes. The [six latest promotions](2026-12-14-turns-vectors-and-switch.md) include two additional pending units. The original ranks 5 and 8 remain open.

This ranking favors small, localized differences in single-function units. It excludes blocked or active entries and files with uncommitted source edits. Fuzzy scores come from the GJXP51 report. Gap is the compiled instruction count minus retail. Offsets refer to retail code. A zero gap still requires strict verification.

| Rank | Unit | Fuzzy | Retail instructions | Gap | Result or first check |
| ---: | --- | ---: | ---: | ---: | --- |
| 1 | [`fn_801b0d64`](../../src/game/fn_801b0d64.cpp) | 100% | 94 | 0 | Promoted 94/94 in `2f7078d` |
| 2 | [`fn_8019fe00`](../../src/game/fn_8019fe00.cpp) | 100% | 97 | 0 | Promoted 97/97 in `59553f1` |
| 3 | [`fn_8019d5dc`](../../src/game/fn_8019d5dc.cpp) | 100% | 134 | 0 | Promoted 134/134 in `fdd07a2` |
| 4 | [`fn_801b1a48`](../../src/game/fn_801b1a48.cpp) | 100% | 116 | 0 | Promoted 116/116 in `ae48c18` |
| 5 | [`fn_8019dff0`](../../src/game/fn_8019dff0.cpp) | 81.5% | 131 | -1 | Open. The 440-byte view copy and corrected level reload recover the instruction count. Parameter allocation and scheduling still differ. |
| 6 | [`fn_801719e0`](../../src/game/fn_801719e0.cpp) | 100% | 131 | 0 | Promoted 131/131 in `b60ae9c` |
| 7 | [`fn_801aea88`](../../src/game/fn_801aea88.cpp) | 100% | 169 | 0 | Promoted 169/169 in `ee6c297` |
| 8 | [`fn_801b8a18`](../../src/game/fn_801b8a18.cpp) | 79.2% | 103 | -4 | Open. A separate HP value before integer conversion recovers the index calculation. ProDG still shares the zero address across timer calls. |
| 9 | [`fn_801ab75c`](../../src/game/fn_801ab75c.cpp) | 100% | 137 | 0 | Promoted 137/137 in `5e5bbde` |
| 10 | [`fn_80173618`](../../src/game/fn_80173618.cpp) | 100% | 137 | 0 | Promoted 137/137 in `06f3cbc` |

### Additional pending units promoted

| Unit | Result |
| --- | --- |
| [`fn_801716a4`](../../src/game/fn_801716a4.cpp) | Promoted 109/109 in `d8dd69d` |
| [`fn_80188da8`](../../src/game/fn_80188da8.cpp) | Promoted 79/79 in `607aee5` |

## December 13, 2026 · Completed batch

All ten units passed strict verification on December 14. The table preserves their original ranking.

| Rank | Unit | Instructions | Promotion |
| --- | --- | ---: | --- |
| 1 | fn_8017e6e0 | 93/93 | `d60ecb4` |
| 2 | player_combo_counter | 57/57 | `4149569` |
| 3 | cvexxcountdownlinkevent_starttimer | 88/88 | `ef22134` |
| 4 | fn_801ae968 | 72/72 | `c3cabd1` |
| 5 | fn_801b63fc | 141/141 | `ba6c98f` |
| 6 | fn_8016bfb4 | 153/153 | `aa74589` |
| 7 | fn_8016cabc | 153/153 | `bf9428e` |
| 8 | fn_8019a564 | 79/79 | `7be5078` |
| 9 | fn_8017a3e4 | 80/80 | `be9d560` |
| 10 | fn_8019fa60 | 88/88 | `b43f9df` |

### fn_8017e6e0

The inline rotationY helper scopes the angles temporary so the position can reuse its stack slot. Copying the three words individually removes the extra saved pointer. The strict verifier matched 93/93, asmcheck counted zero assembly instructions and the relinked DOL passed the retail SHA-1 check.

### player_combo_counter

The [promotion](2026-12-14-player-combo-counter.md) reached 57/57 by sharing the delta and taking the base constant’s address early. The previous source matched 53/57. At offsets 0x48, 0x4C, 0x54 and 0x5C, ProDG used f13 for the positive threshold and f0 for the difference. Retail uses f12 and f1. Sharing a delta between branches fixes those operations but changes the input and scale registers. Keep the positive scale assignment and both clamp paths.

### fn_801ae968

The [final promotion](../units/fn_801AE968/2026-12-14-notes.md) used native allocation and reordered the field initializers to match 72/72.
