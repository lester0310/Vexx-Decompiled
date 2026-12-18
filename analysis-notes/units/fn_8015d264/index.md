---
unit: game/fn_8015d264
symbol: fn_8015D264
status: matched
score: 142/142
updated: 2026-12-18
levers: []
---

# fn_8015d264

## Summary

The upper and lower bars use separate calls through a virtual table. Reload the table for each call. The first eight constants occupy 0x80275580 through 0x8027559F.

## Attempts

- 2026-12-18: Pass both heights directly to the interpolation helper. Naming the first height before the call reversed the bases for zero and 0.21f. Commit 5862864 passed 142/142 with zero assembly and the retail SHA-1. Regenerated the report and dashboard.
- 2026-12-18: removed the `volatile` frame pad and built with `extra_cflags=["-mps-float"]` (paired-single FPR save space; see `sessions/2026-12-18-mps-float-pad-sweep.md`). Result: `OK fn_8015D264 142/142`, DOL SHA-1 OK.

## Sources

- Retail fn_8015D264 in build/GJXP51/obj/game/fn_8015d264.o.
