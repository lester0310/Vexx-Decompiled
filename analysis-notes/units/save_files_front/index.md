---
unit: game/save_files_front
symbol: save_files_front
status: pending
score: 32/32
updated: 2026-12-24
levers: []
---

# save_files_front

## Summary

`CGameSettings`, `CHostInfo`, `CTreeFileManager`, `CLookAheadBuffer` (0x80044A4C-0x80045EFC). `-mps-float` makes no difference here, so the unit does not use it.

## Attempts

- 2026-12-24: 10 to 30 of 32.
- 2026-12-24: `fn_80044A4C` (constructor of `CGameSettings`) 49 to 0: 32 of 32. Two inline functions without parameters hold the constants, and 1e28 is stored in three statements (the PS2 code loads it three times).

## Blockers

None: `fn_80045C68` is exact too.
