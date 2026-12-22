---
unit: game/sn_va_arg
symbol: fn_80004904 (0x80004904-0x800049F8)
status: matched
score: 1/1 functions
updated: 2026-12-22
levers: []
---

# sn_va_arg

SN Systems library code (libsn). `__va_arg` for CodeWarrior argument lists. C, CodeWarrior 1.2.5n (approved for this unit).

## Attempts

- 2026-12-22: **matched and promoted.** Split from `sn_runtime_helpers`, whose page has the evidence. The operand order in the rounding matters: `((size - 1) + over) & ~(size - 1)`. Other orders change one or two registers.
