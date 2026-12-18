# player_combo_counter, December 14, 2026

Commit `4149569` promotes `fn_80181F74` from 53/57 to 57/57. The four differing instructions used f13 and f0 for the positive threshold and difference. Retail uses f12 and f1.

Sharing a function-scope `delta` between the two branches fixed the positive arithmetic but let the compiler reuse the input register for the negative branch's base constant. Taking `&lbl_8027BFC4` before the branches and dereferencing it when computing the span fixed that overlap. The first scheduler could issue the load before the subtraction consumed the input, so both needed distinct registers. The final schedule still places the subtraction between the address setup and load. This reuses the [fn_801ae710 technique](2026-12-08-near-match-queue-promotions.md).

The relocation-aware verifier passed 57/57. The assembly check reported zero instructions. The linked DOL matched retail SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`. The report and dashboard were regenerated.
