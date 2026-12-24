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

- None in the code. `verify_unit.py`, the link and the constants after promotion are not checked.
