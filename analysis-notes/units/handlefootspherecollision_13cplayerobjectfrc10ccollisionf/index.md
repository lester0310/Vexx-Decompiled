---
unit: game/handlefootspherecollision_13cplayerobjectfrc10ccollisionf
symbol: HandleFootSphereCollision__13CPlayerObjectFRC10CCollisionf
status: near-match
score: 649/737
updated: 2026-12-21
levers: [real classes, Normal() reference accessor, empty case 129, SetGround after the copy, -mps-float]
---

# HandleFootSphereCollision__13CPlayerObjectFRC10CCollisionf

## Summary

Handles the sphere at the player's feet touching something: finds walkable ground, stores it, lands the player
and applies heat damage. All 737 instructions are there in the right order except one swapped pair of moves.
The frame is 8 bytes larger than retail and three saved registers are rotated.

## Attempts

- 2026-12-21: rewritten with real classes. `verify_unit.py` → `649/737`, the same with and
  without `-mps-float`. Part of the rest is constants that become exact once the unit owns .rodata
  0x8027A690-0x8027A6B4. Levers: an empty `case 129:` puts the pivot of the first switch
  at 71; `collision.Normal().Dot(...)` through a reference accessor gives the f12/f13 order; copying into
  `m_ground` in the function and then calling `SetGround()` gives the r9/r11 order of the first copy; the damage
  amount is a parameter of a member function; `CDamageInfo` is 24 bytes.
- 2026-12-21: 0 instruction differences reached, but only with fake code, so NOT promoted
  (`docs/matching-method.md` section 3). It took a `vector3` local that is never used, next to `position`, and
  `if (collision.m_kind & 256) stops = 0;` near the end with `m_kind` an `unsigned char`.

## Blockers

- What the fake version proves about the real source:
  1. Two vectors are in scope together somewhere before the damage block (their merged slots hold `CDamageInfo`).
  2. `collision` is still used after the call to `fn_8017AD40`, in code that disappears after liveness is computed.
     Only a test that the combiner folds did this, such as a flag bit that cannot exist in a narrow field.
     Uses removed earlier (unused locals, empty ifs) have no effect; uses removed later leave a load behind.
- Next step: find the real field widths of `CCollision` (96-103) and look for a flag test on them in sibling
  functions. One removed block may explain both points.

## Sources

- `analysis-notes/evidence/compiler-lever-playbook.md`, player and camera units.
