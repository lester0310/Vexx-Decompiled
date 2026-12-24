---
unit: game/enemies_electricute_discharge
symbol: fn_801C1AE8
status: matched
score: 1/1
updated: 2026-12-24
levers: []
---

# enemies_electricute_discharge

## Summary

Tests if the player is between two Electricutes. Earlier attempts are in [enemies_csliph](../enemies_csliph/index.md).

## Attempts

- 2026-12-24: `verify_unit.py --all` -> `OK fn_801C1AE8 100/100`. The squared distance writes every difference twice, `(a.x - b.x) * (a.x - b.x) + ...`, instead of three local floats.

## Blockers

- None.
