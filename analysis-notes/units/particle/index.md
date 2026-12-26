---
unit: game/particle
symbol: particle
status: matched
score: 72/72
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
- 2026-12-23: **`RenderOne` (`fn_8009F5E8`) equal in retail's order.** `range_check.py` 40 EXACT, 32 CONST, 0 FAIL. The body is a `static inline` helper (`RenderParticle`) before `Render`; the late
  `RenderOne` only forwards to it. Evidence: the two strings of `RenderOne` come before the constants of `Render` in retail, and strings are written when a body is parsed. The calls are fixed when
  the body is parsed, so Rotate2D, Align and CameraPosition, which follow, stay calls. A second copy of the constants of `RenderOne` (0x8026540C) fits the removed separate copy of the helper.
  The names are **inferred**. The idea "late but not expandable" is not needed. Read in the compiler: with the interface known, a function that cannot be inlined is written at once, not late.
  - `-finline-functions` on a source without the `inline` words is wrong too: the constructor, `Delete` and `UpdateEffectiveTime` become late, and retail has them early.
- 2026-12-23: the same evidence for the string of `UpdateAnimation`: it comes before the constants of `SetupAnimation`, so it is in a helper before it (`SetTexture`, **inferred** name).
- 2026-12-23: `.rodata` 0x80265118-0x802654B0, `.data` 0x802A6260-0x802A6268 and `.bss` 0x80308248-0x80308264 split. DOL SHA-1 OK with the unit `NonMatching`. The zero of the zero vector is read from
  the named array at 0x802653C0, whose other 12 words nothing reads. **Inferred**: the zero word at 0x802A6264, without which the linked `.data` is 4 bytes short.
  `verify_unit.py` 40/72: it accepts constants only when the whole `.rodata` is equal, and 28 bytes at 0x8026540C are missing (0x378 of 0x398).
- 2026-12-23: the 28 bytes: 1.0, 0.0, 0.5, -2.0, -0.00001, 0.00001 (the constants of `RenderOne` again) and 1.0. Nothing reads them. Forms measured with `range_check` rules:

  | Form | EXACT/CONST/FAIL | `.rodata` (0x398) | `.text` (0xaa38) |
  |---|---|---|---|
  | Committed: helper `static inline` | 40/32/0 | 0x378 | equal |
  | Named array at the end of the file | 40/32/0 | right size, 28 bytes too early | equal |
  | Helper as a normal (comdat) inline | 40/32/0 | 0x378, no separate copy | equal |
  | Both helpers global, separate copies kept | 72/0/0 | 0x398 | 0xb360 |
  | Own up to 0x8026540C, later constants by label: best form | 47/23/2 | - | two sizes or registers differ |
  | **Exception**: both separate copies in `.stripped`, unit linked | **72/72, DOL SHA-1 OK** | equal | equal |

  - By label, about 50 forms. AlignCamera, AlignAxis, AlignFlat, AlignFlatDown, AlignWorld, RotateZ and RotateY become exact. Open: `fn_8009E7A4` (984 of 1000 bytes: the compiler forwards the label
    values of `up`, retail reads the vector back from memory) and `RenderOne` (563/579: the zero gets 4 references instead of 3, so f29, f30 and f31 rotate). Cause: `integrate.c` drops
    `RTX_UNCHANGING_P` of a named constant in an expanded body, but not of a compiler constant. `RenderOne` must be an expanded body.
  - Parallel runs of `range_check.py` share one output file and give wrong scores. Give each run its own object.

- 2026-12-23, second check by another session. The gap is between `SetEmitIndex` and `AlignCamera`. Five more forms without the exception, `.rodata` against retail (0x398, gap at 0x2F4):
  local static array in `AlignCamera`, or in an inline helper called there: right size, wrong from 0x280; in `SetEmitIndex`: 0x390, and `.text` 0xa968; explicit template static member: right size, wrong
  from 0x2DC (written before all late functions); template static member that is only named: 0x378, not written.
  The exception with a `MATCHING_BUILD` guard and the unit linked: **72/72, DOL SHA-1 OK**. With only `RenderParticle` stripped, or `IsNotOne` itself in place of a second function: 40/72, `.rodata` 0x390.
- 2026-12-23: **Matched, 72/72, DOL SHA-1 OK.** The project owner approved the exception for this unit only (recorded in `AGENTS.md`). The second function is named `DiffersFromOne` in the source.
- 2026-12-26: the file owns more of its data: .rodata 0x802650A8-0x802654B0 (was 0x80265118-0x802654B0). `verify_unit.py` -> 72/72 functions, `main.dol` identical.
- 2026-12-26: The compiler writes the method table of CParticle; the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 72 of 72 functions exact.

## Decision: `.stripped` (approved 2026-12-23)

Applied, behind `MATCHING_BUILD`. Two functions get `__attribute__((section(".stripped")))` and lose `static`: `RenderParticle` and a copy of `IsNotOne` that `AlignCamera` uses. `sym_fixups.json` gets
the `"stripped"` entry. Unlike `GC_Engine`, both bodies are real code that runs as expanded copies. Only the second function is a guess (known: one constant, 1.0). A port drops the attribute.

## Blockers

- None.
