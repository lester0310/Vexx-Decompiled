---
unit: game/fn_801bb990
symbol: fn_801BB990
status: matched
score: 418/418
updated: 2026-12-23
levers: [-mps-float, own rodata, function statics with own .bss, named constant for pool order, in-place vector3 members, two separate early returns]
---

# fn_801BB990

## Summary

Handles a player attack on Yabu's big fireball. The PS2 name is
`HandleAttackFromPlayer__Q36Bosses12CNormalYabu216CYabuBigFireballFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf` (0x114B50, 1312
bytes). The matcher does not list it: it was found by its place after `HandleCollisionToActor` (`fn_801BB820`) and by its call to
`CCreature::HandleAttackFromPlayer` (`fn_801CE574`), and the PS2 code has the same structure. The older description "CMonsterYabu phase
transformations and breath attacks" is wrong. Matched, DOL gate pending.

## Attempts

- 2026-12-23: start, early draft with `extern const` floats and raw offsets. `verify_unit.py` -> `FAIL size 1480/1672`.
- 2026-12-23: rewritten from the retail and PS2 code with real classes, virtual calls and `vector3` members that work in place (`-=`, `*=`,
  `NormalizeXZ`, `RotateY`, as in `SpawnShadowLegion`). Aligned diff against retail (own script, 418 retail instructions):
  - `attack == 8 || attack == 7` in one test: folded to `addi/cmplwi`, 412 instructions. Two separate `if` blocks with `return`, as on PS2,
    give retail's `cmpwi r30,8; cmpwi cr4,r30,7` and one merged body.
  - Fields 1428 and 1429 as `bool` are stored with `stw` (4 bytes); they are `unsigned char`.
  - Distance helper with `const vector3&` arguments: 416 instructions, wrong load order, and the shared 0.0 went to a GPR (`lwz`/`stw`).
    With `const CActor*` arguments (as in `fn_8019B070`): 418 instructions, 27 lines differ, all from the frame size and constant addresses.
  - Without `-mps-float` the frame is 136 instead of 152 bytes. The flag fixes it (8 extra bytes for each of f30 and f31). There are no
    `psq_st`/`psq_l` here: the saves stay `stfd`/`lfd`, and only the frame grows.
  - Constant order: retail has 0.5236 before 100.0 in `.rodata`. `const float turn = 0.5235988f;` before the vector work gives it.
    `(away *= 100.0f).RotateY(0.5235988f)` does not. A plain `float turn` or a later place in the block works too.
- 2026-12-23: the unit owns `.rodata` 0x80282AB0-0x80282AD8 and `.bss` 0x8031EB28-0x8031EB38 (two `static float` cosines and their guards,
  mapped in `tools/sym_fixups.json`). `verify_unit.py` -> `OK fn_801BB990 418/418`; `asmcheck.py` -> 0; `lint_fakes.py game/fn_801bb990` -> 0
  blocking; `.rodata` bytes equal the retail object's. The DOL gate was not run in this worktree.

## New levers

- **Frame 8 bytes too small for each saved FPR, but the saves are plain `stfd`.** Mechanism: `-mps-float` reserves the extra bytes even where
  the saves stay `stfd`, so a missing `psq_st` does not rule the flag out. Template: `extra_cflags=["-mps-float"]`. Before: frame 136, 27 lines
  differ. After: frame 152, only constant addresses and labels differ.
- **A shared 0.0 sits in a GPR (`lwz r29`; `stw r29`), retail keeps it in f30, and a distance test before it loads its fields in another order.**
  Cause: the inline distance helper takes `const vector3&`. Template: `static inline float FlatDistanceSquared(const CActor* a, const CActor* b)`
  that reads `a->m_position.x`. Measured alone on the final source: with references 91 lines differ and 416 instructions; with actor pointers
  only the 15 lines with constant addresses and labels differ, and 418 instructions. The allocator reason was not looked up in the dumps.
- `bool` members are 4 bytes here: measured alone, two `bool` flags give two `stw` where retail has `stb`.

## Blockers

- None. Open: the DOL gate.

## Sources

- `src/game/fn_8019b070.cpp` (function static, distance helper, `sym_fixups.json` entry), `src/game/spawnshadowlegion_q26bosses15cbasenormalyabufrc7vector3.cpp`.
