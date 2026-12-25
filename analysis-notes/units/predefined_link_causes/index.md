---
unit: game/predefined_link_causes
symbol: predefined_link_causes
symbol: fn_8005B898

status: matched-instructions
score: 4/4
updated: 2026-12-24
levers: []
---

# predefined_link_causes

## Summary

Conditions such as the time of day.

## Attempts

- 2026-12-24: no change (3/4).
- 2026-12-24 (constants): the unit owns `.rodata` 0x8025C738-0x8025C918 in `splits.txt`; every word equals retail and `verify_unit.py` gives 3/4. The property lists of the cause classes and the table
  of time range changes are defined here; `link_event_parameters` reads them. Only `fn_8005B898` (time of day range) blocks it.

## Blockers

## Attempts

- 2026-12-24: `fn_8005B898` (time of day range) 31 to 26 of 178 instructions different; ours has 177. `hour` in a local variable and `isInside = wasInside = false` give retail's start.
  Left: retail copies `self->hour` once more in the first block (`mr r8,r4`; the first branch uses r8, the last one r4), and `isInside`/`wasInside` have r31/r3 in retail, r3/r31 in ours.
  By the allocation priorities `wasInside` needs two more uses than now (10, `isInside` has 12). `wasInside = previous ? old < end || old >= start : false` gives retail's registers for both,
  but moves the `li r3,0` behind the branch (179 instructions, 11 to 15 different).
  Tried without a match (about 80 forms): order of the declarations, `int` or `const` locals, helper functions for the ranges, a second copy of `hour` (also `const`, by reference, modified in place),
  `start` declared at the top, single exits, `if (previous)` in five shapes. Best idea: the source of the extra copy of `hour`; with it `minutesPerHour` moves to r4 as in retail.
- 2026-12-24 (match/leftovers): 3 of 4 exact, `fn_8005B898` 31 to 5 differences (177 of 178 instructions): `everyHour` is declared before `everyDay`, and the last branch tests only `!everyHour`.
  Left: retail copies the hour (`mr r8,r4`) before the first branch and uses the copy for the start of the first range, and the original in the last one; the copy of `minutesPerHour` is then in r4 and not in r3. It looks like a
  copy made by the common-expression pass (PRE). About 90 forms tried: a local for the hour at three places, `start` set early and changed later, nested branches, inline functions for the minutes of a day.
- 2026-12-24 (PS2-first pass): 4/4. `fn_8005B898` 5 to 0: the last branch is `else if (everyDay || !everyHour)`. The second test looks redundant, but the PS2 code has it.
- 2026-12-24 (match/linkup): the unit was linked since `0dd4e0de`, but the image did not link: the property tables at 0x8025C918-0x8025CEF0 (data of the image) use the names "N", "C" and "Types" of this unit (0x8025C73C, 0x8025C744, 0x8025C7B0), which were unnamed literals here. They have labels now; still 4/4, main.dol SHA-1 OK. The shared literals show that this unit and `link_event_parameters` were one original file.
