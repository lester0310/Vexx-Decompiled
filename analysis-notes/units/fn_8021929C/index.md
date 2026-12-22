---
unit: game/fn_8021929C
symbol: fn_8021929C
status: pending
score: 0/2
updated: 2026-12-22
levers: []
---

# fn_8021929C

## Summary

Matrix-by-vector products (0x8021929C-0x80219344), with and without translation. Cut from post_processing_effects on 2026-12-22.

## Attempts

- 2026-12-22: plain C++ written for reference. It does not match.

## Blockers

- Both functions are paired-single assembly in retail (`psq_l`, `ps_madd`, `ps_sum0` on fixed registers, no stack frame). They need an approved entry in `docs/asm-exceptions.md` to match.
