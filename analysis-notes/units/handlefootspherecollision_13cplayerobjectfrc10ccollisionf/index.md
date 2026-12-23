---
unit: game/handlefootspherecollision_13cplayerobjectfrc10ccollisionf
symbol: HandleFootSphereCollision__13CPlayerObjectFRC10CCollisionf
status: matched
score: 737/737
updated: 2026-12-22
levers: [real classes, Normal() reference accessor, empty case 129, SetGround after the copy, -mps-float, stand-in block]
---

# HandleFootSphereCollision__13CPlayerObjectFRC10CCollisionf

## Summary

Handles the sphere at the player's feet touching something: finds walkable ground, stores it, lands the player
and applies heat damage.
It is exact with one stand-in block, see Exception.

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

- 2026-12-22: matched, 737/737, with the stand-in block, approved by the project owner. The block is behind `MATCHING_BUILD`
  (defined for this unit in `configure.py`) and reads the byte at 96 through a cast, so `CCollision` has no guessed field.
  Without the define, the unit compiles to the same 737 opcodes in the same order; only registers and stack offsets differ.
- 2026-12-22: recheck of the stand-in block: 39 differences without it. A plain block with two vectors, a range test on the byte (23 each), an unused reference (39) and unused copies (55) are not exact.

## Exception

The stand-in is not recovered code. What retail proves:

- `collision` is used after the last `if (update)` block. At 0x8EC `r3` is loaded before `r4`, the order for a register that is still
  needed after the call to `fn_8017AD40`; and `collision` is in r29 because r30 is taken by `&m_groundNormal`, so both live together.
- Two vectors were in scope there: `CDamageInfo` sits in their merged 32-byte stack slot.
- The condition was one that only the combiner folds, such as a sign test on an unsigned narrow value. A local `false` flag is not
  folded and leaves `li r0,0; cmpwi r0,0`.

What is unknown: the condition, the field and what the block did. The PS2 function has no such block.

## Sources

- `analysis-notes/evidence/compiler-lever-playbook.md`, player and camera units.
