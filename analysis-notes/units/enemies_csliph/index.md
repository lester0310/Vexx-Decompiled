---
unit: game/enemies_csliph
symbol: enemies_csliph
status: split, two functions open
score: 90/92
updated: 2026-12-24
levers: []
---

# enemies_csliph

## Summary

Code of an enemy that hides in the ground (`enemies_burrower_*`), the Electricute, which attacks in pairs (`enemies_electricute_*`), and a leaping enemy
(`enemies_leaper_*`). Split into eleven units that own their constants. Nine match (90 of 92 functions). Open: `fn_801C0E5C` in `enemies_burrower_hide` and
`fn_801C1AE8` in `enemies_electricute_discharge`. Shared classes: `src/game/enemies_electricute.hpp`.

## Attempts

- 2026-12-24: rewritten on `creature.hpp` with `-mps-float`; 67 to 90 of 92. What the hard functions needed:
  - `fn_801C11B0`: `self->partner` is written out each time, no local reference.
  - `fn_801C1864`, `fn_801C2638`: the calls that set a `safe_ptr` return a value (`linkPointer`, `copyPointer`). The limits at 0x8031EB88 are `const`.
  - `fn_801C1DC8`: the start of the charge is written out for both partners; an inline helper moves the load of 1.0.
- 2026-12-24, `fn_801C0E5C`, 70 instructions, only their order differs (15 positions). Retail loads the constant 3.0 after the first words of the copy, and 0.0 after
  the store of the time; ours loads them one place earlier. `CopyOf()` (a copy that a function returns) gives the direct stack addresses of retail. Tested without
  success: about 40 forms (block copy, words, members, helpers by value and by reference, one variable for both places, the time as a local).
- 2026-12-24, `fn_801C1AE8`, 100 instructions, 8 differ: `fsubs` of the Y distance stands one load later in retail, and so two register pairs are swapped. Tested without
  success: about 35 forms (all orders of the three differences, limit `const` or not, helper with an actor, sum in steps, `middle` through helpers, `Collision` first).
- 2026-12-24: `fn_801C0E5C` still 15 positions. Retail loads the constants after the stores; only constants in a struct or array that is not `const` give part of that order (11), and that is no real form.
- 2026-12-24: `fn_801C1AE8` still 8 differ. About 36 more forms of the loop and the temporaries, no gain.
