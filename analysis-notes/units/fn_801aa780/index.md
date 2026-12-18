---
unit: game/fn_801aa780
symbol: fn_801AA780
status: matched
score: 138/138
updated: 2026-12-18
levers: []
---

# fn_801aa780

## Summary

The material update interpolates between two of 24 samples. Retail copies 96 bytes to the stack in 24-byte groups.

## Attempts

- 2026-12-18: Assign a structure containing all samples, then index its array directly and keep the wrapped index expression inside the second access. Commit 5835f04 passed 138/138 with zero assembly and the retail SHA-1. Regenerated the report and dashboard.
- 2026-12-18: removed the `volatile` frame pad and built with `extra_cflags=["-mps-float"]` (paired-single FPR save space; see `sessions/2026-12-18-mps-float-pad-sweep.md`). Result: `OK fn_801AA780 138/138`, DOL SHA-1 OK.

## Sources

- Retail fn_801AA780 in build/GJXP51/obj/game/fn_801aa780.o.
