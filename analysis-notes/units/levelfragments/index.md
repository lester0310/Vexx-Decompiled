---
unit: game/level_fragments
symbol: level_fragments
status: matched
score: 9/9
updated: 2026-12-24
levers: []
---

# level_fragments

## Summary

Breakable pieces of a level.

## Attempts

- 2026-12-24: 7/9 to 8/9. The real `operator new` (not an inline wrapper) tells the compiler that the memory is fresh: loads move before the stores of the new object (`Add__15CLevelFragmentsFi`).
- 2026-12-24 (match/linkup): **complete**, 9/9, .rodata 0x8025A6E8-0x8025A6F4 (1, 9.8, 0), main.dol SHA-1 OK. `lbl_8025A6F0` was 0x78 bytes in `symbols.txt`; it is a float of 4, followed by unused debug strings (`lbl_8025A6F8`). These constants come after those of Level.cpp and its debug strings, so this is a file of its own.
- 2026-12-26: the file owns more of its data: .rodata 0x8025A530-0x8025A6F8 (was 0x8025A530-0x8025A6F4). `verify_unit.py` -> 19/19 functions, `main.dol` identical.

## Blockers

Level fragments and the constructor of the level properties (0x80052C50-0x80052FE8).

## Attempts

- 2026-12-24: `fn_80052EBC` (constructor of `CLevelProperties`, 38 instructions): 23 -> 10 different in `check.py` (5 when the names of the temporary registers are ignored). Lever: the members are set in an inline `Clear()`, so their constants are loaded late.
  Still different: retail loads 0 and 9.8 one after the other, then stores z, negates 9.8 (`fneg`), stores 112, y, x, 108. Ours stores x between the two loads. Tried: about 550 forms (order of the
  statements, chains, `Set` by value and by reference, 9.8 as literal, `const`, `static const` and label, `y = 9.8; y = -y`). A literal `-9.8f` in `Set(0, -9.8f, 0)` gives retail's order of loads and
  stores, but as one constant without `fneg`. Best idea: find a form in which the negation stays, but the scheduler sees it with the priority of a plain load.
- 2026-12-24 (PS2-first pass): 9/9. `fn_80052EBC` 5 to 0. `y = -StandardGravity()`, an inline function that returns 9.8, keeps the `fneg` and gives retail's order; the settings are set by an inline function first, the vector and
  the two -1 in the constructor. Found by a search over 8,400 bodies. The PS2 code gives only the order of the groups. Both function names are INFERRED.
- 2026-12-26: joined from `level_fragments` and the second part of `level_fragments_suite`, on the shared `CActor`. The border at 0x80052670 comes from the PS2 addresses (0x28E600 to 0x291BF0). 0x80052E90 is the static initializer: `gravityUnit` is set by an inline function. `actor->CActorSiblingLinks::m_next` gives no null check; a cast to the base class does.
