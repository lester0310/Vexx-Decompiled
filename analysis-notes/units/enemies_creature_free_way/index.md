---
unit: game/enemies_creature_free_way
symbol: fn_801CA1F4
status: matched
score: 1/1
updated: 2026-12-24
levers: []
---

# enemies_creature_free_way

## Summary

Looks for a free way around an obstacle.

## Attempts

- 2026-12-24: `verify_unit.py --all` -> `OK fn_801CA1F4 301/301` (34 differences before). The index of `ways[]` is a variable that gets 0, 1 and 2, not a literal, and the loop starts in the order cosine, `i`, `best`.

## Blockers

- None.
