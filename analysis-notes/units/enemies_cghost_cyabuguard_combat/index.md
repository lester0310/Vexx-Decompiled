---
unit: game/enemies_cghost_cyabuguard_combat
symbol: enemies_cghost_cyabuguard_combat
status: matched
score: 96/96
updated: 2026-12-24
levers: []
---

# enemies_cghost_cyabuguard_combat

## Summary

Code of the ghost, the lunging enemy, the guard, Flink and the respawner. Matched, 96 of 96, as eight units that own their constants: `enemies_cghost_fade_away`,
`enemies_lunge_target`, `enemies_lunger_modes`, `enemies_cghost_modes`, `enemies_flink_update`, `enemies_cyabuguard_attack`, `enemies_flink_modes`,
`enemies_respawner_update`. Shared classes: `src/game/enemies_ghost_guard.hpp`.

## Attempts

- 2026-12-23 (night/matching-progress): fn_801E29D4 6/8 (store order 548 vs 544; ruled out reordering and int* p). fn_801E2E8C 25/26 (andis. vs andi. on `& 4`; ruled out short/unsigned short casts, 24/26). Restored.
- 2026-12-23 (night/matching-progress): CYabuGuard::ExitRecoverMode (68 B): body recovered (float 1.0 to offsets 1296/900 around CCreature::ExitRecoverMode call), but C++ member definition mangles to ExitRecoverMode__10CYabuGuardP10CYabuGuard; retail symbol is unmangled CYabuGuard::ExitRecoverMode. extern "C" wrap of the class did not change mangling. Left as stub.
- 2026-12-24 (evening): rewritten on `creature.hpp` with `-mps-float`; 77 to 96 of 96. What the hard functions needed:
  - `fn_801E1D64`: the step function takes its target as `const float&`. That gives the order of the constants 0.0 and 0.61 and their registers.
  - `fn_801E3350`: `KindBit(kind) & mask` with an inline function; `mask & (1 << n)` directly becomes a shift to the right.
  - `fn_801E223C`, `fn_801E427C`: the distance takes two actors, not two positions. `Square(2.0f)` as an inline function keeps the multiplication.
  - `fn_801E410C`: the limit 0.5 as a `const float` at the top, for the constant order.
- 2026-12-24, exception for `fn_801E3BB4` (approved by the coordinating session, delegated decision of 2026-12-23):
  1. **Levers.** All six rows on tail merging in the playbook, and about 250 forms (returns, `switch`, `goto`, loops, inline setters, conditional last arm, return
     types of the virtual call and of the function). Best without the exception: 4 instructions differ (function returns `bool`), as a plain `void` function 9 differ.
     With `bool changed = ...` in all three branches: 42/42. A `changed` in only one branch, or inside the setter, does not match.
  2. **Earlier approvals of this kind.** `pairs` in `light_manager`, `phase` in `player_claw_slash`: also a value that nothing reads, with a trace in retail.
     Unlike those, the trace here is the shared end of the calls (a call at the end of a plain function never shares its end in any function of the game that we match).
  3. **Port.** The function picks the next mode of an enemy after an attack: mode 6, 12 or 1. `changed` adds nothing to it and never has an effect. Its name and purpose are
     guesses. A port can drop it.
- 2026-12-24, later: the exception for `fn_801E3BB4` is **withdrawn**. `ChangeMode()`, an inline helper that keeps the result in a local and returns it, gives 42/42
  without the unused value `changed` in the function. Found on `fn_801DACB4` in `enemies_rex_attack`.
