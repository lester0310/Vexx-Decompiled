---
unit: game/pad_opponent_choice
symbol: fn_801EF838
status: near-match
score: 0/1
updated: 2026-12-24
levers: []
---

# pad_opponent_choice

## Summary

The opponent in the pad game chooses a pad. Earlier attempts are in [enemies_mascot_player_climb](../enemies_mascot_player_climb/index.md).

## Attempts

- 2026-12-24: 7 more forms of the first loop (list by reference, inline functions for the loop, second pointer for the end): 9 to 66 differ. Best stays 8.
- 2026-12-24: 90 more forms (iterator classes, `!=` by value and by reference, named copies of the end, three loop kinds): 8 stays the best. Branch at 0xa4 differs only because of the moved copy. Next: the compare uses the copy `r4`, so the copy
  exists before cse2 and its load was not merged by combine; look for a source form that puts the load and the copy in different basic blocks.

## Blockers

- 8 of 180: retail copies the end of the list to `r4` BEFORE the first compare; ours copies it after the compare to `r12`, which moves three registers. Best idea: an iterator class whose `!=` takes a copy of the end.
