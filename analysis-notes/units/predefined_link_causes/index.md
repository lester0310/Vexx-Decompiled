---
unit: game/predefined_link_causes
symbol: predefined_link_causes
status: open
score: 3/4
updated: 2026-12-24
levers: []
---

# predefined_link_causes

## Summary

Conditions such as the time of day.

## Attempts

- 2026-12-24: no change (3/4).

## Blockers

- `fn_8005B898` (time of day range): 31 of 178 instructions differ. `isInside` and `wasInside` are in `r3` and `r31`, retail has them in `r31` and `r3`, and retail keeps a copy `mr r8,r4` of the hour. Tried: order of the declarations, `int` flags, `hour` as a local, `everyDay`/`everyHour` as expressions or in the other order, the table value in a local (30 to 50 differ). Best idea: the hour is read twice into two variables.
