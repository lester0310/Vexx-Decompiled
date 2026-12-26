---
unit: game/particle_system
symbol: particle_system
status: matched
score: 26/26
updated: 2026-12-23
levers: []
---

# particle_system

## Summary

`CParticleSystem`: spawns, sorts, culls and draws the particles of a level. 0x800A12AC-0x800A35FC, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `15/26`. The project report counts 26/26, because it ignores constants that the unit does not own yet.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-particle_system.md).
- 2026-12-23: `verify_unit.py --all` 26/26, `asmcheck.py` 0, `lint_fakes.py` 0, and **DOL SHA-1 OK in a test build with the unit linked**. The missing double is the constant of an inline
  member, `MaxParticles`, that `UpdateFrameRateCulling` uses. `.rodata` 0x80265680-0x80265918 is split and equal (664 bytes). Set back to `NonMatching`: see "Decision".
- 2026-12-23: **Matched, 26/26, DOL SHA-1 OK, without an exception.** The unit owns `.rodata` 0x80265680-0x80265908 only. The double at 0x80265908 stays in the retail data, and
  `DetermineFrameRateCullDistance` reads the 0.0 at 0x80265910 through its label. `MaxParticles` and the `.stripped` entry are removed.
- 2026-12-26: The compiler writes the method table of CParticleSystem; the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 26 of 26 functions exact.

## Decision: no exception

The request was to remove the separate copy of an inferred inline member (`MaxParticles`) through `.stripped`. On 2026-12-23 the project owner approved it only if no known lever of the
playbook solves the case. One does (the `sdk_gx_transform` row), so the approval was not used. All forms measured (`.rodata` of the full range is 664 bytes, `.text` must be 0x2350):

| Form | Functions EXACT | `.rodata` | `.text` |
|---|---|---|---|
| **Own the range up to the constant, read the 0.0 by its label (used)** | 26/26 | 648 of 648 equal | 0x2350 |
| Inline member, separate copy removed (the exception) | 26/26 | equal | 0x2350 |
| Inline member, separate copy kept | 26/26 | equal | 0x2380 |
| Unused inline function | 26/26 | equal | 0x237c |
| Named constant after the last string | 25 + 1 CONST: one function reads its double 8 bytes too late | equal | 0x2350 |
| Named constant at the place of the function | 15 + 11 CONST | different from 0x80265730 | 0x2350 |
| Unused `static` function | 15 + 11 CONST | different from 0x80265730 | 0x237c |
| Local `static const double` in the late function before or after | 15 + 11 CONST, or 15 + 10 and 1 FAIL | 656 | 0x2350, 0x2224 |
| No helper, member defined in the class, or `static inline` function | 15 + 11 CONST | 656, double missing | 0x2350 |

## Blockers

- None.

The source file was `particle_system.cpp` until 2026-12-26; it is `ParticleSystem.cpp` now.
