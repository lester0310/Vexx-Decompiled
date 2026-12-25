---
unit: game/link_event
symbol: link_event
status: open
score: 35/36
symbol: fn_800595BC
status: match
score: 36/36
updated: 2026-12-24
levers: []
---

# link_event

## Summary

Events that a link sends.

## Attempts

- 2026-12-24: 22/36 to 35/36.
- 2026-12-24: the seconds-to-frames factor in `fn_800588B4` was wrong by one bit; it is `-1.0f / 60.0f` (0xBC888889).

## Blockers

- `verify_unit.py` reports FAIL with `reloc=None/None` for functions with float or string literals: the unit has no `.rodata` range in `splits.txt` yet. `check.py` counts them as exact and `constants.py` finds no wrong value.
- `fn_800595BC`: 88 of 389 instructions differ. Retail keeps the result of the sender test in `r31`, ours in `cr4`, and ours has one more `addi r24,r25,1`. About 25 forms were tried (flag as bool, int and enum, test inside and before the loop, inline functions, order of declarations). Best idea: the flag is assigned in more than one place, so that it cannot live in a condition register.
## Attempts

- 2026-12-24: 36/36. `fn_800595BC` (`CLinkEvents::Start`) exact, from 88 of 389 different: in the parent loop of `CLinkEvent::Send` the first actor is `CActor* const start`.
  Without the `const`, the compiler keeps one register less and the whole allocation moves.
