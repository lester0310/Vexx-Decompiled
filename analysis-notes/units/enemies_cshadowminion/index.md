---
unit: game/enemies_cshadowminion
symbol: enemies_cshadowminion
status: matched
score: 33/33
updated: 2026-12-21
levers: []
---

# enemies_cshadowminion

## Summary

Shadow minion modes, then the follower creature that was a separate source file.

## Attempts

- 2026-12-21: Wrote all 33 functions; `-mps-float` for the frame of fn_801C0210. Health tables need a reference bound before the index is computed. The word at 0x80282DF8 has no reader and starts the second file's constants, so it is defined as its own constant. Hash OK. Result: matched, 33/33.
