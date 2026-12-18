---
unit: game/fn_80167990
symbol: fn_80167990
status: matched
score: 234/234
updated: 2026-12-18
levers: []
---

# fn_80167990

## Summary

The first three radii are distinct mutable data symbols. The rotated copies reuse those radii and one temporary vector.

## Attempts

- 2026-12-18: Use the actual radius symbols for each virtual call and reuse one temporary when rotating the centers. Commit 74d5c83 passed 234/234 with zero assembly and the retail SHA-1. Regenerated the report and dashboard.

## Sources

- Retail fn_80167990 in build/GJXP51/obj/game/fn_80167990.o.
