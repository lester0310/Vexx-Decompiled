---
unit: game/handlefootspherecollision_13cplayerobjectfrc10ccollisionf
symbol: HandleFootSphereCollision__13CPlayerObjectFRC10CCollisionf
status: near-match
score: 649/737
updated: 2026-12-22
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

- 2026-12-22: `-mps-float` added. `verify_unit.py` still says 649/737; a diff that ignores moved offsets says 698. Exact only with a stand-in, so still NonMatching.
  One vanished block explains everything, instead of the two separate fakes above:
  `int kind = collision.m_kind; if (kind < 0) { vector3 a; vector3 b; stops = 0; }` after the last `if (update)` block,
  with `m_kind` an `unsigned char` at 96. The block can also hold real vector maths, for example
  `(collision.m_position - ground.m_position * 2.0f).LengthSquared()`; both are exact.

## Blockers

- Something after the last `if (update)` block (or at its end) uses `collision` and has two vectors in scope, and leaves no
  code. Proof in retail: at 0x8EC `r3` is loaded before `r4`, the order for a register that is still needed after the call
  to `fn_8017AD40`; `collision` is in r29 because r30 is taken by `&m_groundNormal`, so both live at the same time; and
  `CDamageInfo` sits in a merged 32-byte slot.
- The condition must be one that only the combiner folds, such as a sign test on an unsigned narrow field. A local
  `false` flag is not folded and leaves `li r0,0; cmpwi r0,0`.
- The contents of the block are unknown. The PS2 function has no such block and copies `CCollision` 80-103 as whole words,
  so the narrow field is not confirmed. Promotion needs the project owner's approval of a stand-in.

## Sources

- `analysis-notes/evidence/compiler-lever-playbook.md`, player and camera units.
