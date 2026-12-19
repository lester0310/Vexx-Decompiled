---
unit: game/fn_80175520
symbol: fn_80175520
status: matched
score: 141/141
updated: 2026-12-18
levers: [typed-struct-layout, inline-vec3-ops, sched1-reg-dead-order, sym-fixups-reloc]
---

# fn_80175520

## Summary

`fn_80175520` (564 B, 141 insns). Matches 141/141 in pure ISO C++98 under stock flags
with a `tools/sym_fixups.json` alias for `CWallClimber::Position`.

## Attempts

- 2026-12-18 (matched 141/141, promoted): pure ISO C++98, 0 asm:
  1. Replaced raw pointer offsets and `struct { Vec3 tmp; int pad[3]; } loc` with typed `Self80175520` and direct `self->pos0 = self->climbers[0]->Position()` assignments (shrank frame from 72 B to retail 40 B, `stmw r29,28(r1)`).
  2. Added inline `Vec3::Zero()`, `Vec3::operator-=`, and `Vec3::Length()` so `Vec3 diff` reuses `8(r1)` and reloads `4(r29)` after `diff.y = lbl_8027A498`.
  3. Wrote `self->lowIdx = 2; self->highIdx = 2;` so `sched1` `REG_DEAD` emits `2548(r31)` before `2544(r31)`.
  4. Added `["Position__12CWallClimber", "CWallClimber::Position"]` under `"fn_80175520.o"` in `tools/sym_fixups.json` (same pattern as `fn_801744cc.o` / `fn_801752f4.o`; left unstaged per pre-existing dirty-file rules).
  5. `verify_unit.py --all` → `OK fn_80175520 141/141`, `asmcheck.py` → 0 asm.

## Blockers

- None (matched 141/141; `tools/sym_fixups.json` hunk left unstaged for follow-up commit).
