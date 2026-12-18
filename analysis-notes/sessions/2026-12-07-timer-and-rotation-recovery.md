# Timer and rotation recovery — file thresholds met

## CVexxCountdownLinkEvent::StartTimer

`src/game/cvexxcountdownlinkevent_starttimer.cpp` improved from 75.70% to **90.193184%** file-level objdiff similarity. Retail code returns the newly created actor after spawning it; the recovered signature now returns that pointer. The retail `rlwinm ...,31,31,31` extracts input bit 1, so the second timer option now uses `(flags >> 1) & 1`, correcting the previous bit-31 extraction. Timer options are written through the observed subobject at `actor + 0x27C`, and the count clamp follows the retail loop.

## fn_8016F340

`src/game/fn_8016f340.cpp` improved from 83.49% to **87.148575%**. Retail preserves yaw in a saved floating-point register before calling the angle-normalization helper and stores the resulting yaw afterward. The source now caches `rot.y` before the call, applies the selected turn increment to that scalar, and stores it before applying the rotation. No build flags or game state decisions were changed.

## Validation

Both configured ProDG source builds pass; `tools/asmcheck.py` reports zero assembly instructions for both. Relocation-aware unit verification still fails: these are approximate recoveries, not byte-exact promotions. Both remain `NonMatching`, and no linked-DOL claim is made. Final scores are recorded in `empty-stubs-recovery-current-2026-12-07-report.json`.
