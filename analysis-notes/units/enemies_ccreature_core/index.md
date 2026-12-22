---
unit: game/enemies_ccreature_core
symbol: enemies_ccreature_core
status: matched
score: 84/84
updated: 2026-12-22
levers: []
---

# enemies_ccreature_core

## Summary

Core creature behaviour: modes, targets, return and failed-step handling (0x801CE084-0x801CF960). Owns .rodata 0x802842FC-0x802843A8. Built with `-mps-float`.

## Attempts

- 2026-12-22: the last two functions. `HandleFailedStep`: `fn_801C9EF0` takes a third argument, the actor, which is still in r5; without it the allocator ranks `self` above `actor`. Reading the callee's use of its registers showed it. `fn_801CF280`: the flag value 1 is a parameter of the inline helper `setModeFinished`, not a literal inside it. Result: matched, 84/84.
