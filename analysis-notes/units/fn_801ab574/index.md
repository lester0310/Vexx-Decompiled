---
unit: game/fn_801ab574
symbol: fn_801AB574
status: matched
score: 122/122
updated: 2026-12-18
levers: []
---

# fn_801ab574

## Summary

Both failed actor checks lead to the same fallback. Only the valid path needs the vectors and collision record.

## Attempts

- 2026-12-18: Scope the temporaries inside the successful branch and take both destination and hit addresses before the first position read. Commit d505f0f passed 122/122 with zero assembly and the retail SHA-1. Regenerated the report and dashboard.

## Sources

- Retail fn_801AB574 in build/GJXP51/obj/game/fn_801ab574.o.
