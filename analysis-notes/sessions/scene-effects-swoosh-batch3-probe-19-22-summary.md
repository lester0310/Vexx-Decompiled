# CSounds follow-up: probes 19–22

Neon, this pass tested 30 new source variants using the prior attempts as controls. **No new function reached an exact relocation-aware match.** The retained diagnostic candidate freshly rechecked at **53/55**. No sound unit was promoted.

| Function | Retained result |
| --- | --- |
| `fn_80080610` | **OK 81/81** |
| `FindSoundVirtualMicrophone` | **108/123**, exact 492-byte size and 80-byte frame |
| `IsSoundWithinDistance` | **436/440 bytes**, correct 192-byte frame |

## New results

- [Probe 19](scene-effects-swoosh-batch3-probe-19.md): eight wrapper, storage and listener-lifetime controls. Single-object wrappers remove the array constructor loop but also lose the retail pointer copy and change saved-register allocation. The correct-size forms remain 108/123.
- [Probe 20](scene-effects-swoosh-batch3-probe-20.md): nine transform-load, field-representation, constructor and result-lifetime controls. Every variant retained the original two failure scores.
- [Probe 21](scene-effects-swoosh-batch3-probe-21.md): six lazy matrix-getter and assignment-expression controls. Getter inlining and argument order did not create the retail pointer transition; by-value multiplication increased size.
- [Probe 22](scene-effects-swoosh-batch3-probe-22.md): seven trivial-vector/array and boolean return-context controls. Trivial factories introduced additional code; initialized class-array storage was 4 bytes short. No distance variant reached 440 bytes with the correct code.

The current blocker is still the compiler's use of the position's first component: retail reads it from the stack in the microphone search loop, then through the saved position pointer during the matrix transform. The retained candidate instead canonicalizes the transform's first component back to the stack and schedules the dependent operations differently. Treat this as an observed code-generation difference, not proof of an unknown original source layout.

The 15 microphone word differences are unchanged and remain listed in the [existing handoff](scene-effects-swoosh-batch3-latest-handoff.md). The listener function also retains its control-flow/return-block difference and candidate constant-section relocation that must be resolved before integration.

All probes used the already-established diagnostic `-mps-float` setting. Production sound source, `configure.py`, splits, symbol fixups and dashboard were not modified by this pass. Passing scratch functions do not establish an integrated DOL match; no integration gates were claimed.

[Fresh full 55-function verification](../runs/sessions-work/scene-effects-swoosh-batch1/retained-recheck-after22.txt) · [Recheck script](../runs/sessions-work/scene-effects-swoosh-batch1/recheck_retained.py)
