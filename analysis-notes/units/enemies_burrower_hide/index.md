---
unit: game/enemies_burrower_hide
symbol: fn_801C0E5C
status: matched
score: 1/1
updated: 2026-12-24
levers: []
---

# enemies_burrower_hide

## Summary

An enemy waits in the ground. Earlier attempts are in [enemies_csliph](../enemies_csliph/index.md).

## Attempts

- 2026-12-24: `verify_unit.py --all` -> `OK fn_801C0E5C 70/70`. 15 differences gone: the moves by 3.0 and the test of the remaining time are inline functions (`MoveDown`, `MoveUp`, `WaitInGround`), with the constants inside them.

## Blockers

- None.
