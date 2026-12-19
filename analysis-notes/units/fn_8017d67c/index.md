---
unit: game/fn_8017d67c
symbol: fn_8017D67C
status: matched
score: 197/197
updated: 2026-12-18
levers: [inverted-flag-test, const-ref-velocity, inline-bool-helpers, real-vtable-class]
---

# fn_8017d67c

## Summary

`fn_8017D67C` (788 B, 197 insns). Matches 197/197 in pure ISO C++98 under stock flags
(0 asm, 0 blocking/0 review lint, no splits or `sym_fixups.json` needed).

## Attempts

- 2026-12-18 (matched 197/197, promoted): pure ISO C++98, 0 asm, 0 lint findings:
  1. Fixed inverted poly flag test (`!col->m_Poly->HasFlag(0x20)` where `int HasFlag(int m) const { return (m_Flags & m); }`), emitting `andi. r9,r0,0x20; mfcr r0; extrwi r0,r0,1,2`.
  2. Direct `const vector3& vel = self->GetVelocity();` with `vel.X*vel.X + vel.Y*vel.Y + vel.Z*vel.Z` and `extern "C" const vector3 m_ZeroVector__6CActor` + `extern "C" int WallInFrontOfPlayer__13CPlayerObjectCFRC10CCollision(...)`.
  3. Inline `bool` member helpers on `CActor`/`CPlayerObject` reproduce all materialized bools (`li 1 / bne / li 0 / cmpwi`), with `self->MatchesMask(other->m_Mask21C)` and `(m & (m_Mask220 | m_Mask224))` matching exact operand orders.
  4. Real `CActor`/`CPlayerObject` hierarchy with `virtual int CanInteractWith(CActor*)` at vtable `+0xF0` (vptr at `+0x260`).
  5. `verify_unit.py --all` → `OK fn_8017D67C 197/197`, `asmcheck.py` → 0 asm.

## Blockers

- None (matched 197/197).
