---
unit: game/fn_80174920
symbol: fn_80174920
status: matched
score: 164/164
updated: 2026-12-21
levers: [matrix-schedule, inline-accessor, rodata-split]
---

# fn_80174920

## Summary

Turns the player to face away from a ledge edge: transforms both ends of the edge to
world space, takes the heading, and sets the rotation. Owns `.rodata`
0x8027A454-0x8027A45C.

## Attempts

- 2026-12-21: draft at 134/164 (scratch build, not installed in `src/`), saved in
  [`2026-12-21-draft.md`](2026-12-21-draft.md). About 1,000 shapes tried. What helped:
  - A real class layout with `m_edge` at 14340 and `World()` containing the dirty check.
  - Each end point is a separate call on `self->m_edge`, written through an
    out-parameter into a local in its own block.
  - `Set(0, angle - pi/2, 0)` for the final rotation; constructor forms add a copy.
- 2026-12-21: 164/164. The grip member is read through an inline accessor,
  `self->Grip().Right() - self->Grip().Left()`, where `Grip()` returns a const reference. This is
  the same lever as `fn_8016e2c8` and fixes both matrix multiplies. The register tie blamed
  earlier was a side effect. `angle -= 1.5707964f` on its own line keeps the result in `f1`, and
  `rotations` is declared first.

## Blockers

None.
