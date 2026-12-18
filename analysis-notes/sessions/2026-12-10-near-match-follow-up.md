# Near-match follow-up — 2026-12-10

This batch started with the saved `fn_801ae968` candidate and used the stock ProDG configuration. No candidate passed relocation-aware verification in full. The existing DOL still matches retail.

| Unit | Checked-in baseline | Result of this batch | Remaining difference |
| --- | --- | --- | --- |
| `fn_801ae968` | 73 instructions, retail 72 | Existing [55/72 candidate](../runs/sessions-work/near-match-open/fn_801ae968/best_55of72.cpp) reproduced | The initialization sequence first differs at `0x40`. |
| `fn_8015f0bc` | 89 instructions, retail 95 | [89/95](../runs/sessions-work/near-match-open/fn_8015f0bc/best_89of95.cpp), correct size | Four Y/Z multiply and store instructions and two scale-constant relocations. |
| `fn_801bac3c` | 91/139 | [117/139](../runs/sessions-work/near-match-open/fn_801bac3c/best_117of139.cpp) | The first normalization still starts with the wrong load at `0xC8`. |
| `player_combo_counter` | 55 instructions, retail 57 | 43/57 in this batch | Earlier work records 49/57. The materialized clamp uses different FPRs and the zero setup is swapped with the null comparison. |
| `fn_8016673c` | 33 instructions, retail 41 | Candidate size reached 40 instructions | Explicit volatile stores preserved most overwritten stores. Base-register placement and store order still differ. |

## fn_801ae968

The prologue, four fill calls and epilogue still match in the 55/72 candidate. Source sweeps varied address-taking, field qualification, statement order, and raw versus typed stores modeled on the matched sibling `fn_801b0078`. A separate literal-pool trial and a C-mode permuter pass also left a residual. The best verified candidate remains the existing one. The retail `0x40–0x8C` sequence requires all three address setups and the two flag and vtable writes to interleave with the float loads and stores.

## fn_8015f0bc

The retail `cror` after each squared-length comparison selects greater-than-or-equal. Re-reading the live fields after the inverse-square-root call restores the direct arm. Mixed direct-field and pointer accesses plus a three-word copy restore the copy into the output vector. Supplying the scale as a literal in the final call restores the chained floating-point argument copies. The candidate still emits a literal-pool relocation at that call and a named relocation for the other use of the same value. A future ownership change needs both uses reconciled with the retail float at `0x802759DC`. The other four differences are at `0xE0–0xEC`. Retail computes the Z product in `f12` before the Y product and stores Z before Y.

## fn_801bac3c

Explicit X/Y/Z subtraction declarations and stores in source order, followed by the retail squared-length expression, bring the opening block through `0x7C` into line. Matching the second squared-length and final dot-product operand order also closes those blocks. The remaining first normalization needs the X difference loaded and stored before the forward-vector calculation, with the later Z difference computation spanning the materialized comparison. Hoisting both constant addresses as in `fn_801af1e0` did not close this variant.
