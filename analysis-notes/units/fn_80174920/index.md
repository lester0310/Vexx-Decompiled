---
unit: game/fn_80174920
symbol: fn_80174920
status: open
score: 134/164
updated: 2026-12-21
levers: [matrix-schedule, inline-method, out-parameter]
---

# fn_80174920

## Summary

Turns the player to face away from a ledge edge: transforms both ends of the edge to
world space, takes the heading, and sets the rotation. The draft has the exact size
(656 B); only float register choices in the two matrix multiplies differ.

## Attempts

- 2026-12-21: draft at 134/164 (scratch build, not installed in `src/`), saved in
  [`2026-12-21-draft.md`](2026-12-21-draft.md). About 1,000 shapes tried. What helped:
  - A real class layout with `m_edge` at 14340 and `World()` containing the dirty check.
  - Each end point is a separate call on `self->m_edge`, written through an
    out-parameter into a local in its own block.
  - `Set(0, angle - pi/2, 0)` for the final rotation; constructor forms add a copy.

## Blockers

- The local `y` and `x` pseudos tie in local-alloc priority, so `y` gets `f0`; retail
  gives `f0` to `x`. In the matched `fn_801744cc` two extra integer instructions fall
  inside `y`'s live range and break the tie (24 against 22 in the `.lreg` dump). The
  second scheduling pass then reorders the loads because of the register reuse.
  Next idea: find what puts one more instruction in `y`'s live range.
