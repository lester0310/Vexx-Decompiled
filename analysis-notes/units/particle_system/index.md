---
unit: game/particle_system
symbol: particle_system
status: pending
score: 26/26 (not promoted: decision open)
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
  member, `MaxParticles`, that `UpdateFrameRateCulling` uses. `.rodata` 0x80265680-0x80265918 is split and equal (664 bytes). Set back to `NonMatching`: see "Open decision".

## Open decision: the separate copy of `MaxParticles`

The compiler writes a separate copy of every inline member of this file. The original linker removed the copies that nothing calls, but kept their constants. Our linker does not remove them.
`MaxParticles` is in the section `.stripped`, and `symfix.py` removes that section (`"stripped"` entry in `tools/sym_fixups.json`).

1. **Tested** (`range_check.py`; `.rodata` of 664 bytes; `.text` must be 0x2350 bytes):

   | Form | Functions EXACT | `.rodata` | `.text` |
   |---|---|---|---|
   | Inline member, separate copy removed (in the source) | 26/26 | equal | 0x2350 |
   | Inline member, separate copy kept | 26/26 | equal | 0x2380, so the DOL is wrong |
   | No helper, conversion written out | 15 + 11 CONST | 656, double missing at 0x80265908 | 0x2350 |
   | Member defined in the class | 15 + 11 CONST | 656, the same | 0x2350 |
   | `static inline` function | 15 + 11 CONST | 656, the same | 0x2350 |

   Plain data cannot stand there: the compiler writes it before the constants of the late inline functions.
2. **Earlier approval of the same kind:** `GC_Engine` only (two stand-in functions in `.stripped`). There the bodies are guesses and nothing calls them. Here the function is used and works, and
   every function of the unit is exact with it. Its name and its one caller are inferred.
3. **What it does:** it returns the particle limit of the level as a float. `UpdateFrameRateCulling` uses it to lower the limits after a slow frame. It runs, expanded in place. A port keeps it as a normal
   inline function: without `MATCHING_BUILD` the section attribute is not there.

## Blockers

- The decision above.
