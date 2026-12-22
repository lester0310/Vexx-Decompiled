---
unit: game/fn_801766c0
symbol: fn_801766C0
status: matched
score: 589/589
updated: 2026-12-21
levers: [real classes, nested bool part test, Restart() method, HasNoState accessor, -mps-float, own rodata]
---

# fn_801766C0

## Attempts

- 2026-12-21: rewritten with real classes. Levers: `State()` as `HasNoState() ? 0 : m_state->m_id` gives the
  pointer copy; three fields set in one member function (`Restart()`) keep store-load-store order for the
  constants; `part == 0 && !IsLimb(part)` with `IsLimb` a bool wrapper around another bool wrapper leaves the
  `li r0,0; cmpwi r0,0; bne` behind (each level uses up one constant-folding pass); the ledge test is written
  out twice and merged by the compiler (a `bool&` helper forces `respond` onto the stack).
- Trap: an in-class inline that uses operators defined later in the class emits real calls to them. Define
  `Flatten()` after the operators. `verify_unit.py` → `589/589`.

## Blockers

- None (resolved 2026-12-21).

## Open question

- `part == 0 && !IsLimb(part)` is a redundant check, and `IsLimb` only wraps `IsNotFeet`. The form was found by
  search. Retail does carry the leftover `li r0,0; cmpwi r0,0; bne`, so some doubly wrapped test was there, but
  its real name and meaning are unknown. If this is judged a fakematch, set the unit back to NonMatching.
