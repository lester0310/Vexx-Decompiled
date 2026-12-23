---
unit: game/fn_80164168
symbol: fn_80164168
status: matched
score: 1093/1093
updated: 2026-12-23
levers: [mps-float-frame, reversed-conditional, inline-box-setter]
---

# fn_80164168

## Summary

PS2 name `CPlayerAttack::ApplyPlayerAttack(const vector3&, CPlayerObject&, int) const` (high). Tests one
frame of a player attack against the level, applies it to every actor that it touches, and bounces the player back
from obstacles. Exact by `verify_unit.py`; the full DOL gate is still pending.

It has three paths: a sphere at a point fixed to the player, the first frame of a positioned attack (a sphere
at the given position), and later frames (a sphere that sweeps from the recorded position).

## Attempts

- 2026-11-23: first full reconstruction, 4392 bytes against 4372. See
  [`2026-11-23-recovery.md`](2026-11-23-recovery.md). It describes the behaviour well, but its flat
  helpers, its `extern const` constants and the stock flags hid the original structure.
- 2026-12-23: rewrote the source with the types and inline functions of the matched sibling
  [`fn_80166250`](../fn_80166250/index.md) (`CFlags::Has`, `CanCollide`, `xcolor`, `CQuickVector`). Added
  `-mps-float`, and a `.rodata` split 0x80276F7C-0x80276F88 for the literals 0, 0.5 and -1.
  Result: 4356 bytes, 1043 instructions in common with retail (sequence diff, not `verify_unit.py`).
- 2026-12-23: moved the box construction into an inline `CBox::SetSphere(center, radius)`. `verify_unit.py` →
  `1089/1093`.
- 2026-12-23: wrote the start point as `!last ? player->m_Position : last->m_Position`. `verify_unit.py` →
  `OK fn_80164168 1093/1093`. Four forms that test `last` or use `GetPosition()`, a reference or a pointer
  with the arms the other way round stayed at 1089/1093.
- Checks on the final source: `asmcheck.py` → 0 asm instructions. `.rodata` is the same 12 bytes in both
  objects, the undefined symbols are the same, and no other retail object refers to the three constants.
  `lint_fakes.py` → 3 blocking findings, all `padding-member` (hex-sized padding in `CCollision`,
  `CLevel` and `CActor`); `fn_80166250` has the same kind. They need real field names, not a new spelling.
  The DOL gate was not run here.

## New levers

- **Frame 8 bytes too small per saved FPR** (known lever, playbook "Frame is 8 bytes larger per saved FPR").
  Retail has `stfd f30`/`f31` and no `psq_st`. Without `-mps-float` the final source gives a frame of 1568
  bytes against 1584; every other instruction is the same. The earlier 1592-byte result with the flag came from the old
  source, so a frame sweep on a draft does not rule the flag out.
- **Address chosen by a conditional: which arm comes first.** Retail computes one address, tests, and
  overwrites it (`addi r7,r3,24; cmpwi r3,0; bne; addi r7,r29,72`); ours had the test on the other arm
  (`cmpwi r3,0; addi r7,r29,72; beq; addi r7,r3,24`). The compiler computes the **second** arm first
  and overwrites it with the first arm. So `!p ? a : b` gives `b` first, and `p ? b : a` gives `a` first.
  1089/1093 → 1093/1093.
- **Box or vector filled through a second register.** Retail stores the first field with `8(r1)`, the others through
  `addi r11,r1,8`, and reads the source vector again for each field. Fields assigned one by one in the
  function give direct `n(r1)` stores and one read. An inline member function that takes the center by reference
  gives the retail form, in both places where it is used. 4356 bytes → exact size, 1089/1093.

## Blockers

- None.

## Sources

- PS2 build: `ApplyPlayerAttack__13CPlayerAttackCFRC7vector3R13CPlayerObjecti` (3500 bytes) for the order of
  tests, the callee names and the temporaries.
