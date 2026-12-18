---
unit: game/fn_8015be34
symbol: fn_8015BE34
status: matched
score: 181/181
updated: 2026-12-17
levers: []
---

# fn_8015be34

## Summary

The 32-byte records start at byte 228. With all 21 float constants in retail order, six instructions differed around the first random draw.

## Attempts

- 2026-12-17: Scale the original index before incrementing the count, add the base offset after the count store and form the pointer after the draw. Commit 9082ad8 passed 181/181 with zero assembly and the retail SHA-1. Regenerated the report and dashboard.

## Sources

- Retail fn_8015BE34 in build/GJXP51/obj/game/fn_8015be34.o.
