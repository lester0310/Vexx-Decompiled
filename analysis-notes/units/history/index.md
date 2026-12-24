---
unit: game/history
symbol: history
status: matching
score: 24/24
updated: 2026-12-24
levers: []
---

# history

## Summary

`CHistory`, `CHistories` and `CHistoryFile` (0x80045EFC-0x80046F80). All functions are exact by `tools/match/check.py`; not promoted yet.

## Attempts

- 2026-12-24: 21 to 24 of 24. Levers: `string(text, a, b)` called directly instead of a `substr` inline; a class that derives from its vector base with an empty inline constructor; `item = history = 0; id = 0`.

## Blockers

- `verify_unit.py game/history --all` gives 19 of 24: the other five differ only in the address of their strings (`.rodata` against `lbl_`), whose values are equal. The `.rodata` split and the link are still to do.
