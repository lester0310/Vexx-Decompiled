---
unit: game/fn_8015cb8c
symbol: fn_8015CB8C
status: matched
score: 132/132
updated: 2026-12-18
levers: []
---

# fn_8015cb8c

## Summary

The two coordinates feed a virtual call before the animation adjusts the draw position. The seven floats occupy 0x80275484 through 0x8027549F. The next 40 bytes contain an unrelated string. The split landed in concurrent commit 00886e8 and the promotion corrected the symbol boundary.

## Attempts

- 2026-12-18: Copy both coordinates after the setup calls and initialize alpha before the test. Reuse alpha for both default scales. Commit 8249732 passed 132/132 with zero assembly and the retail SHA-1. Regenerated the report and dashboard.

## Sources

- Retail fn_8015CB8C in build/GJXP51/obj/game/fn_8015cb8c.o.
