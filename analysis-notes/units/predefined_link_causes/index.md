---
unit: game/predefined_link_causes
symbol: fn_8005B898
status: near-match
score: 3/4
updated: 2026-12-24
levers: []
---

# predefined_link_causes

## Attempts

- 2026-12-24: `fn_8005B898` (time of day range) 31 to 26 of 178 instructions different; ours has 177. `hour` in a local variable and `isInside = wasInside = false` give retail's start.
  Left: retail copies `self->hour` once more in the first block (`mr r8,r4`; the first branch uses r8, the last one r4), and `isInside`/`wasInside` have r31/r3 in retail, r3/r31 in ours.
  By the allocation priorities `wasInside` needs two more uses than now (10, `isInside` has 12). `wasInside = previous ? old < end || old >= start : false` gives retail's registers for both,
  but moves the `li r3,0` behind the branch (179 instructions, 11 to 15 different).
  Tried without a match (about 80 forms): order of the declarations, `int` or `const` locals, helper functions for the ranges, a second copy of `hour` (also `const`, by reference, modified in place),
  `start` declared at the top, single exits, `if (previous)` in five shapes. Best idea: the source of the extra copy of `hour`; with it `minutesPerHour` moves to r4 as in retail.
