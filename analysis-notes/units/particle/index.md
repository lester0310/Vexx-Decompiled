---
unit: game/particle
symbol: particle
status: pending
score: 39/72
updated: 2026-12-23
levers: []
---

# particle

## Summary

`CParticle`: spawning, movement, bouncing, colour, alignment, animation and drawing. 0x800955A4-0x8009FFDC, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `39/72`. The project report counts 66/72, because it ignores constants that the unit does not own yet.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-particle.md).
- 2026-12-23: three more functions equal, found from the allocator's priorities and the stack slots. `range_check.py` 39 EXACT, 30 CONST, 3 FAIL (was 26 CONST, 7 FAIL).
  - `fn_80099A58` (SetupAnimation) 178/178: the frame rate is stored in each branch of an `if`, not through one `?:`.
  - `fn_800965C8` (AdvanceColorSingle) 215/215: the midpoint is read inside its branch, and the ramp has four branches, two equal pairs that the compiler merges. The two extra
    references put `fraction` (priority 5470) above `middle` (5000). A `?:` for the condition gives 3750 and swaps f10 and f11. All 72 statement orders gave no change.
  - `fn_8009829C` (BouncePhysics) 653/653: `BounceFast` declares `along` and `across`, the vectors of `Bounce`, and does not use them. **Inferred**: retail reserves their two stack slots
    and never writes them. Six forms without unused vectors keep the 6 different words. The same kind of unused local is in `fn_80172058` and `fn_80196f8c`.
- 2026-12-23: order of `RenderOne` (`fn_8009F5E8`), not solved. Facts:
  - It is the only late function that calls late functions placed before it (`fn_8009E4A0` Rotate2D, `fn_8009E4C0` Align, `fn_8009F3A0` CameraPosition).
  - Compiler source: late functions are written in the order in which their bodies end (`mark_inline_for_output`, `finish_file`), and a call is expanded when the body is known and
    `RTX_INTEGRATED_P` is set. So with plain `inline` functions the body cannot come after Rotate2D and still call it.
  - PS2 has the late functions spread through the file in the same order (SetEmitIndex, AddVelocity, SetIsAlive, ... GetRoot, Render, LoadSound, SetSounds). By that order `fn_8009DDA4`
    (ApplyFormulas) also stands before Advance, which calls it. `SetIsAlive` and `SetEmitIndex` are expanded in later functions, so both kinds exist in this file.
  - `-finline-functions` on the present source: no gain, and it moves other functions out of order.
  - Next idea: find what makes a function late but not expandable (`DECL_DEFER_OUTPUT` with `inlinable == 0`: see `start_function` in `cp/decl.c`).
- 2026-12-23: `Spawn` 725/725: the matrix comes from an accessor by value (`spawn.Matrix()`) and goes to a setter by const reference. `range_check.py` 39 EXACT, 31 CONST, 2 FAIL.
- 2026-12-23: `fn_80095FD0` (UpdateColor) from 82 to 16 different lines, 381 of 382 instructions. `BlendTo` fills the colour in place, alpha first and through a byte parameter (`li r17,-1`), and the
  colour parts of both branches share their variables. Left: retail copies the definition pointer (`mr r11,r9`) and uses r11 in the two-colour branch, r9 in the three-colour branch. 19 forms
  of the two branches gave no better result. With the inner `if` turned round (start and end colours first) the size is right, but the blocks change places (28 lines).
- 2026-12-23: `fn_80095FD0` (UpdateColor) 382/382. `range_check.py` 39 EXACT, 32 CONST, 1 FAIL. The type is read into a local, then the definition pointer; the two-colour branch reads
  through the pointer, and the three-colour branch assigns it again before its last read. **Inferred**: that repeated assignment (`def = m_pDef;`) changes nothing in the program. Without it
  (4 forms) one instruction is missing. Why it works: `make_regs_eqv` in `cse.c` prefers the copy only when its last use is after the path and after the last use of the original.
  - No effect: 126 combinations of accessor or local pointer at the six reads, 15 inline condition helpers, a folded loop at three places, shared colour variables.

## Blockers

- `fn_8009F5E8` (RenderOne; order in the file: 576/579 CONST when defined after `Render`). Then the split of the constants.
