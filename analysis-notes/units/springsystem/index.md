---
unit: game/spring_system
symbol: fn_800EE2F8
status: matched
score: 9/9
updated: 2026-12-23
levers: [pointer-instead-of-reference, named-intermediate-values]
---

# spring_system

## Summary

`CSpringSystem`: point masses joined by damped springs. `fn_800EE2F8` is `ApplyForces`. It adds gravity and drag to each point, then the force
of each spring to its two points. PS2 name: `ApplyForces__13CSpringSystemFfP16CStructuralPoint` (its first argument is a float that ours does not declare).

## Attempts

- 2026-12-23: `fn_800EE2F8` 224/224, was 39 instructions different, all in the springs loop. Two changes:
  - `first` and `second` are pointers (`&points[...]`), not references. References left 41 differences, pointers none.
  - The PS2 code computes `(distance - length) * strength` and `dot(velocity, along) * damping / distance` as two values and negates their sum.
    The source now has `spring` and `drag` for them.
  - `first->force += force` is worse (218 instructions). Keep `first->force = first->force + force`.

## Blockers

- None.

The source file was `spring_system.cpp` until 2026-12-26; it is `SpringSystem.cpp` now.
