---
unit: game/level_fragments
symbol: level_fragments
status: open
score: 8/9
updated: 2026-12-24
levers: []
---

# level_fragments

## Summary

Breakable pieces of a level.

## Attempts

- 2026-12-24: 7/9 to 8/9. The real `operator new` (not an inline wrapper) tells the compiler that the memory is fresh: loads move before the stores of the new object (`Add__15CLevelFragmentsFi`).

## Blockers

- `fn_80052EBC`: 23 of 38 instructions differ (17 with the best statement order). The stores of 1.0 are scheduled before the loads of 9.8 and 0.0. Tried: literals, chained assignments, a vector constructor, `extern float`, a search over the statement order. Best idea: constants as `const float` before a block, or stores made twice (playbook, 2026-12-24).
