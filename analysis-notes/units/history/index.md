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

`CHistory`, `CHistories` and `CHistoryFile` (0x80045EFC-0x80046F80). All functions are exact by `tools/match/check.py`; complete.

## Attempts

- 2026-12-24: 21 to 24 of 24. Levers: `string(text, a, b)` called directly instead of a `substr` inline; a class that derives from its vector base with an empty inline constructor; `item = history = 0; id = 0`.
- 2026-12-24: complete, 24/24. Owns `.rodata` 0x80259CF0-0x80259DFC and `.data` 0x802A4A50-0x802A4A60.
- 2026-12-26: The compiler writes the method table of CHistory; the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 24 of 24 functions exact.
