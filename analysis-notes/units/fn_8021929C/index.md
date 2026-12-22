---
unit: game/fn_8021929C
symbol: fn_8021929C
status: matched
score: 2/2
updated: 2026-12-22
levers: []
---

# fn_8021929C

## Summary

Dolphin SDK matrix-by-vector products (0x8021929C-0x80219344), with and without translation. Cut from post_processing_effects on 2026-12-22.

## Attempts

- 2026-12-22: plain C++ written for reference. It does not match.
- 2026-12-22: matched. Both are whole paired-single `asm` functions, built with CodeWarrior like their neighbour `fn_8021922C`, under the group approval for hand-written SDK functions (`docs/asm-exceptions.md`).
