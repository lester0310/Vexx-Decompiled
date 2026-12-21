---
unit: game/player_cliff_shimmy
symbol: fn_80168B1C
status: matched
score: 167/167
updated: 2026-12-21
levers: [copy then subtract vector, -mps-float]
---

# fn_80168B1C

## Attempts

- 2026-12-21: 167/167. `-mps-float`, own `.rodata` 0x80279EF8-0x80279F10.
- The platform movement is a copy of the position followed by `-=`; `Position() - LastPosition()`
  gives a shorter function.

## Blockers

- None (resolved 2026-12-21).
