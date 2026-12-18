---
unit: game/fn_8016c64c
symbol: fn_8016C64C
status: matched
score: 128/128
updated: 2026-12-18
levers: []
---

# fn_8016c64c

## Summary

The earlier motion value is passed to fn_80169CA0. The displacement instead uses the comparison threshold 0.01f, after the target velocity transfer.

## Attempts

- 2026-12-18: Use the forward call output directly for the dot product and initialize the backward vector by value. This removes the extra vector copies. Commit 862db71 passed 128/128 with zero assembly and the retail SHA-1. Regenerated the report and dashboard.
- 2026-12-18: removed the `volatile` frame pad and built with `extra_cflags=["-mps-float"]` (paired-single FPR save space; see `sessions/2026-12-18-mps-float-pad-sweep.md`). Result: `OK fn_8016C64C 128/128`, DOL SHA-1 OK.

## Sources

- Retail fn_8016C64C in build/GJXP51/obj/game/fn_8016c64c.o.
