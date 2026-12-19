---
unit: game/spawnshadowwraiths_q26bosses15cbasenormalyabufrc7vector3
symbol: SpawnShadowWraiths__Q26Bosses15CBaseNormalYabuFRC7vector3
status: matched
score: 207/207
updated: 2026-12-18
levers: [mps-float, by-value-vector3-ops, loop-hoist-inline, typed-structs, rodata-split]
---

# spawnshadowwraiths_q26bosses15cbasenormalyabufrc7vector3

## Summary

`Bosses::CBaseNormalYabu::SpawnShadowWraiths(const vector3&)` (828 B, 207 insns).
Matches 207/207 + 8/8 B `.rodata` (`0x80282348..0x80282350`, 8-byte aligned) in pure
ISO C++98 with `extra_cflags=["-mps-float"]` (0 asm, 0 blocking lint).

## Attempts

- 2026-12-18 (matched 207/207, promoted): pure ISO C++98, 0 asm, 0 blocking lint:
  1. Needs `-mps-float` (exact 200 B frame, paired-single save area for `f30`/`f31`, `int->float` slot at `104(r1)`, `stmw r14,112(r1)`).
  2. By-value `ForwardInWorld__6CActorCFv`, `BuildAngles__15CSchizoRotationFRC10quaternion`, `CSchizoRotation::Angles()`/`GetAngles()`, `vector3::Normalise(float eps)` (loading `eps` after `ForwardInWorld` so `f31` holds it across both normalizations), and `vector3::operator*=`.
  3. `const vector3& selfPos = self->m_Pos;` and `vector3& f = (fwd *= lbl_80282340);` preserve `r26`/`r28` base accesses at `0x244..0x248`.
  4. Inline `CShadowWraith::SetLifeAndOwner(self, lbl_80282354)` hoists `10.0f` into `f30` after `1.25f` (`f31`); declaring `int link__t8safe_ptr1Z6CActorP6CActor(void*, void*)` fixes the `mr r4,r29; addi r3,r31,1432` tie-break at `0x2e8..0x2ec`.
  5. Typed `CActorBase` / `CShadowWraith` / `CBaseNormalYabuLayout` structs (0 blocking lint).
  6. Added 8-byte-aligned `.rodata start:0x80282348 end:0x80282350` in `config/GJXP51/splits.txt` (0 overlaps, 0 alignment warnings; `tools/sym_fixups.json` already had `Add_ActorInfoList` at line 793).
  7. `verify_unit.py --all` → `OK SpawnShadowWraiths__Q26Bosses15CBaseNormalYabuFRC7vector3 207/207`, `asmcheck.py` → 0 asm.

## Blockers

- None (matched 207/207; `config/GJXP51/splits.txt` `.rodata start:0x80282348 end:0x80282350` left unstaged per pre-existing dirty-file rules).
