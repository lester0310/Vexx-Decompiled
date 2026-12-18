# Motion family recovery — four file thresholds met

| Unit | Before | After |
|---|---:|---:|
| fn_8016bfb4 | 84.62% | 88.50% |
| fn_8016c218 | 83.96% | 87.07% |
| fn_8016e808 | 82.54% | 88.05% |
| fn_8016ef28 | 83.19% | 85.98% |

Scores are file-level objdiff fuzzy similarity, not byte-match percentages.

The first three retail routines load yaw from the local rotation before calling `x_ModAngle2__Ff`, preserving it in f31 across the call. Their source now caches yaw, applies turn increments to that scalar and stores it before applying the rotation. This follows the same recovered pattern as `fn_8016f340`.

`fn_8016ef28` zeroes the vertical velocity component before computing the initial speed magnitude in retail. The source now does so, reloads the threshold at +832 after the magnitude helper, and uses the existing per-object symbol fixup mechanism for AddPhysics, ForwardInWorld and the zero-vector reference. It previously used the full 3D magnitude and incorrect emitted symbol spellings.

All four configured ProDG builds pass and all four assembly checks report zero inline assembly. Relocation-aware verification still fails, so the units remain `NonMatching`; no promotion or linked-DOL claim is made. Final comparison data is stored in `empty-stubs-recovery-current-2026-12-07-report.json`.
