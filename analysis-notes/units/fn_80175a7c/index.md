---
unit: game/fn_80175a7c
symbol: fn_80175A7C
status: matched
score: 96/96
updated: 2026-12-17
levers: [conditional-float-result]
---

# fn_80175a7c

## Summary

For modes 86 and 87, remove the velocity component facing into the collision before forwarding to fn_800C2B9C. The other guarded modes return the default float.

## Attempts

- 2026-12-17: The original object matched 9/96 at fixed offsets. The callee overwrites f1 before reading it. Treating the float as the return value, keeping the two guarded mode reads separate and projecting Y then Z then X gave 94/96. Assigning the first call to the result and returning it after the conditional moved the initial float load past the final argument save. Commit 307547c passed 96/96, zero assembly and retail SHA-1. Regenerated report and dashboard.
- 2026-12-18: removed the `volatile` frame pad and built with `extra_cflags=["-mps-float"]` (paired-single FPR save space; see `sessions/2026-12-18-mps-float-pad-sweep.md`). Result: `OK fn_80175A7C 96/96`, DOL SHA-1 OK.

## Sources

- Retail fn_80175A7C and fn_800C2B9C in actor_hierarchy_behavior_suite.
