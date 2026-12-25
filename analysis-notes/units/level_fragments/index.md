---
unit: game/level_fragments
symbol: level_fragments
status: open
status: partial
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
Level fragments and the constructor of the level properties (0x80052C50-0x80052FE8).

## Attempts

- 2026-12-24: `fn_80052EBC` (constructor of `CLevelProperties`, 38 instructions): 23 -> 10 different in `check.py` (5 when the names of the temporary registers are ignored). Lever: the members are set in an inline `Clear()`, so their constants are loaded late.
  Still different: retail loads 0 and 9.8 one after the other, then stores z, negates 9.8 (`fneg`), stores 112, y, x, 108. Ours stores x between the two loads. Tried: about 550 forms (order of the
  statements, chains, `Set` by value and by reference, 9.8 as literal, `const`, `static const` and label, `y = 9.8; y = -y`). A literal `-9.8f` in `Set(0, -9.8f, 0)` gives retail's order of loads and
  stores, but as one constant without `fneg`. Best idea: find a form in which the negation stays, but the scheduler sees it with the priority of a plain load.
