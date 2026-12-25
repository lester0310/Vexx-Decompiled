---
unit: game/predefined_link_causes
symbol: predefined_link_causes
status: near-match
score: 3/4
updated: 2026-12-24
levers: []
---

# predefined_link_causes

## Attempts

- 2026-12-24 (match/leftovers): 3 of 4 exact, `fn_8005B898` 31 to 5 differences (177 of 178 instructions): `everyHour` is declared before `everyDay`, and the last branch tests only `!everyHour`.
  Left: retail copies the hour (`mr r8,r4`) before the first branch and uses the copy for the start of the first range, and the original in the last one; the copy of `minutesPerHour` is then in r4 and not in r3. It looks like a
  copy made by the common-expression pass (PRE). About 90 forms tried: a local for the hour at three places, `start` set early and changed later, nested branches, inline functions for the minutes of a day.
