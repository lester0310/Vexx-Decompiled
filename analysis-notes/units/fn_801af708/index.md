---
unit: game/fn_801af708
symbol: fn_801AF708
status: matched
score: 235/235
updated: 2026-12-18
levers: []
---

# fn_801af708

## Summary

The first solver takes three float arguments including 9.0f. Its vertical component survives the second solver only when the first succeeds.

## Attempts

- 2026-12-18: Save the Y word before the second call, then restore it conditionally. Negate gravity in its own assignment before multiplying. Commit 24bf4be passed 235/235 with zero assembly and the retail SHA-1. Regenerated the report and dashboard.

## Sources

- Retail fn_801AF708 in build/GJXP51/obj/game/fn_801af708.o.
