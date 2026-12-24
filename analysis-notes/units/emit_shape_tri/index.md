---
unit: game/emit_shape_tri
symbol: emit_shape_tri
status: matched
score: 27/27
updated: 2026-12-24
levers: []
---

# emit_shape_tri

## Summary

End of `CEmit`: the sphere and triangle shapes, the constructor and small methods. 0x8008CBE8-0x8008E0C0, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `22/27`. The project report counts 25/27, because it ignores constants that the unit does not own yet.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-load_particle.md).

- 2026-12-23: still 22/27, source unchanged. `fn_8008CBE8` lacks `mr r31,r26` and 8 bytes of frame. In retail the first register serves the test for 0 and the three conversions to float, the copy serves the
  division and the modulo. All at 2108/2112: points by reference, ring length helper (two forms), `AtLeastOne(points)` in a variable, plain second variable. `AtLeastOne` inline 2140, `Largest` by reference 2156.
  Next idea (not proved): a value that becomes a copy only in cse2, after gcse, plus one more small temporary on the stack. `__ct__5CEmitFv` was not tried again.
  `.rodata` split not made: 0x80263328-0x802633B8, with the "Blocking on..." string at 0x80263374 as a named constant.

## Blockers

- `fn_8008CBE8` 2108/2112 bytes (one register copy missing), `__ct__5CEmitFv` 35/37 (two instructions swapped).
- 2026-12-23 (night/matching-progress): fn_8008CBE8 still size 2108/2112 (missing `mr r31,r26` + 16-byte frame). Ruled out this pass: `unsigned int ringPts = numPts` used for modulo/(float) conversion (443/528, worse); `unsigned int& pts = numPts` (size 2136, worse). Restored original.
- 2026-12-23 (night/matching-progress): __ct__5CEmitFv still 35/37 — scheduler order of `li r4,0` / `mr r3,r27` vs `stw r29,500` differs. Ruled out: `EmitterOwner* ownerPtr = &owner` (no change); swapping `unk1F8`/`level` order (33/37, worse). Restored.
- 2026-12-24: 25/27, no new match. `fn_8008CBE8`: a second counter `unsigned int pts = numPts;` that is used only in one float conversion gives 528/528 instructions with
  only a register swap left (13 lines; retail keeps r26 for `== 0` and the float conversions, r31 for `/ unk48` and `% numPts`). `__ct__5CEmitFv`: 35/37; 120 orders of the
  statements and 12 forms of the link had no effect.
- 2026-12-24 (later): 27/27, promoted with `.rodata` 0x80263328-0x802633B8. `fn_8008CBE8`: the number of points is read twice from the definition (`numPts` for the divisions, `pts` for the rest).
  `__ct__5CEmitFv`: `safe_ptr::link` returns `safe_ptr&`, not `void`; the order of the arguments of a call depends on it. The shared `safe_ptr.hpp` now says so and the whole game still matches.
