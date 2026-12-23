# game/fn_801b8fd4

- Symbol: `fn_801B8FD4`, 0x801B8FD4..0x801B99A4, 2512 bytes. Owns `.rodata` 0x80282944..0x8028295C (24 bytes).
- PS2 name: `Bosses::CMonsterYabu::HeadTrackCallBack(const matrix4*, const matrix4*, const vector3&, int, void*)`. The table
  gives it as low confidence. The PS2 code has the same calls, field order and arithmetic, so the name fits.
- State: 628/628 by `verify_unit.py`. The full DOL gate has not been run yet.

## Attempts

- 2026-12-23: start: `FAIL size 2256/2512` (59.6% fuzzy). Rewrote it from the engine math inlines that matched units use
  (`InvertSRT`, `TransformNoTranslate`, `RotateY`, `PreRotateZ`, `Pitch`, `Yaw`): 534/628, retail length.
- 2026-12-23: took `CLook& look` before the first `GetBoneMatrix` call and wrote `0.1f * x_MinAngleDiff(...)`: 545/628.
- 2026-12-23: named the constant, `const float turnRate = 0.1f;`, before the two calls: 580/628. This put its `lis` before
  the first call and also fixed the `r30`/`r31` swap.
- 2026-12-23: `-mps-float` plus the `.rodata` split: 600/628. The frame went from 592 to the retail 624 bytes. Both direct
  neighbours that save FPRs (`fn_801b8bb4`, `fn_801b99a4`) have the flag too.
- 2026-12-23: pi as `3.1415927f` (0x40490FDB), not `3.14159f`: 628/628. `.rodata` contents and size equal retail.
  `asmcheck.py`: 0 asm instructions.

## Open

- DOL gate: `ninja build/GJXP51/main.dol && shasum -a 1 -c config/GJXP51/build.sha1`.
- `lint_fakes.py` was run for the whole tree only; its findings for this file were not read.
- Member and type names (`CLook`, `CSkeleton`, `m_headMatrix`) are descriptive guesses.

## New levers

- Symptom: hoisted `addi rN,rBase,off` instructions appear in another order than in retail. Mechanism: GCSE inserts them in
  the order of first use in the source (`PRE/HOIST` lines of `-dG`). Template: bind the member reference
  (`CLook& look = self->m_look;`) where retail's order puts it. Together with the operand order of the product: 534 to 545.
