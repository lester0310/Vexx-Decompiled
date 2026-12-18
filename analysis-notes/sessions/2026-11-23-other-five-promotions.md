# Remaining five units near 70% — 2026-11-23

## fn_80197160 — promoted

Strict 46/46 under stock production compilation; zero asm instructions; retail DOL SHA-1 passes; report/dashboard regenerated. Preserve the zero constant address across the collision call and materialize the blocking flag explicitly. This removes the persistent FPR and recovers the three saved GPRs.

Candidate baselines and results: analysis-notes/candidates/other-five-2026-11-23/.

## fn_8019ba54 — promoted

Strict stock 44/44, zero asm instructions, retail hash passes, dashboard/report regenerated. Retail adds the zero Y component directly when computing squared length. Group the full expression rather than accumulating through one variable; capture the threshold address between the Y and Z stores and materialize the >= normalization flag.

## player_death_trigger — behavior corrected; still NonMatching

Retail `subfic r0,r3,0; adde r3,r0,r3` computes `(r3 == 0)`. Prior source incorrectly tested `!= 0`. Correct the test and keep the function's bool return type. Direction vector uses a pointer for X/Z with a direct backing-object Y store. Strict production check now reaches 47/52 at the correct 208-byte size; five instruction positions still differ in direction/radius address setup. No promotion. Zero asm instructions, fallback retail DOL hash, and refreshed report/dashboard pass.

## Constructor residuals

- fn_8019b570 remains unchanged and NonMatching: production 212/216 bytes. An explicit Frame fixes allocator slot offsets and a vector pointer restores size, but initialization and tail store scheduling remain different. Constructor scalar return declarations, typed field views, aggregate initialization, and constant address experiments did not solve it.
- fn_80189790 remains unchanged and NonMatching: production 248/252 bytes. Keeping `self+0xF68` live restores size, but its saved register swaps with the animation constant address; virtual-call setup and vector-copy scheduling also differ. Pointer pool reuse, return-type diagnostics, declaration order, and constant mutability did not solve it.

All three were checked with the production stock compiler as well as isolated native probes; no further exact candidate was found. Rejected candidates remain isolated. No toolchain flags or verifier tolerances were changed.

## Final validated state

Two of the five units promoted, adding **360 complete code bytes**. Report/dashboard: **1,427 complete units**, **181,700 complete code bytes**. Strict verification and assembly checks pass for both promotions; final retail SHA-1 passes. Three units remain explicitly NonMatching, including the behavior-corrected death trigger.

The final report includes other workspace progress in addition to this batch; this batch contributes exactly two units and 360 bytes.
