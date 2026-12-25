---
unit: game/pad_opponent_choice
symbol: fn_801EF838
status: matched-locally
score: 1/1
updated: 2026-12-24
levers: [end-through-reused-variable]
---

# pad_opponent_choice

## Summary

The opponent in the pad game chooses a pad. Earlier attempts are in [enemies_mascot_player_climb](../enemies_mascot_player_climb/index.md).

## Attempts

- 2026-12-24: 7 more forms of the first loop (list by reference, inline functions for the loop, second pointer for the end): 9 to 66 differ. Best stays 8.
- 2026-12-24: 90 more forms (iterator classes, `!=` by value and by reference, named copies of the end, three loop kinds): 8 stays the best. Branch at 0xa4 differs only because of the moved copy. Next: the compare uses the copy `r4`, so the copy
  exists before cse2 and its load was not merged by combine; look for a source form that puts the load and the copy in different basic blocks.
- 2026-12-24 (Fable pass): `fn_801EF838` exact, 180/180 (`check.py` 1 of 1, 0 branch targets, `verify_unit` OK, lint 0 blocking). Form: `IntList::Iterator last(list.end()); near = last.p;
  int* end = near; for (near = list.begin(); near != end; ++near)`. Mechanism (read from the RTL dumps): the end must pass through the long-lived, shared `near`, which is assigned again
  in the same block. Then cse keeps `near` as the canonical register and writes `end = near`; after `near = begin` the temporary is the head of the class, so the first compare uses the
  temporary; gcse cannot propagate the copy (its source changes later in the block); combine merges `near = tmp; end = near` to `end = tmp`, and regmove moves the compare to `end`.
  The `Iterator` temporary between the load and `near` stops the cse swap of `tmp = mem; near = tmp`; without it (`near = list.end()`) there is one more `mr r0,r3` (17 differ).
  Measured before that, 23 forms: reread of `end()` in the loop 39/17, shared `end` 16, shared `last` + struct 11, `do {} while (0)` around the loop 34 to 40, `for (;;)` with `break`, plain forms 9 to 28.

## Blockers

- None. The unit is exact; promotion is for the coordinator.
