---
unit: game/fn_80175754
symbol: fn_80175754
status: matched
score: 136/136
updated: 2026-12-21
levers: [mps-float, own-rodata-literals, callee-int-return-r3-order, vector-operator-refs, ps2-name-recovered]
---

# fn_80175754

## Summary

`CPlayerObject::GrabCliff` (PS2 `GrabCliff__13CPlayerObjectFP6CActorRC10CCollision`
@ 0x00170FE0, tools/ref/vexx_ps2; the GC build ignores its `CActor*` arg). Decides whether
the player can latch onto a cliff: early-outs on a timer field (0x894), state 42, field 0x84C,
and `JinxCanStandHere` (fn_80188234); then either takes a "grabbable collision" branch
(`CanIGrabAWall` fn_801EE5A4 + a vtable state call coded 52) or tries to start both
`CWallClimber`s (fn_801E968C = `CWallClimber::Start`), re-orients them
(fn_801E8C94 = `CWallClimber::Move`), calls `OrientPlayerOnCliff` + a vtable call coded 49,
moves by the delta between `GetPositionBetweenClimbers` (fn_801744CC) and the player position,
and sets fields 0xB10/0xB14.

Recovered 2026-12-20 from a rough stub to a faithful structural reconstruction: control flow,
branch topology, call set and constants all match retail instruction-for-instruction except the
items listed under the first attempt, which the 2026-12-21 attempt resolved.

## Attempts

- 2026-12-20: reconstructed from the retail disassembly + PS2 name. `verify_unit.py` →
  `FAIL size 552/544` (was a 4/544 empty-ish stub). Residual is exactly +2 instructions:
  - **f30 retention (the blocker).** Retail loads its `0.0` argument into volatile `f2` and
    *reloads* it after the first `CWallClimber::Move` call. Ours keeps `0.0` live in
    callee-saved `f30` (extra `stfd f30` + `lfd f30`), because the argument is the
    `extern const float lbl_8027A4A8` pool symbol. Switching the two Move-call zeros to a
    `0.0f` literal dropped the function to **540/544** and eliminated f30 (confirming the
    mechanism — same lever as `wallinfrontofplayer_13cplayerobjectcfrc10ccollision`,
    playbook row "Retail reloads a constant after a call … ours reuses a callee-saved FPR"),
    **but** the literal landed in this unit's anonymous `.rodata` (reloc `.rodata`), not at
    `lbl_8027A4A8`, so the data relocations no longer match retail.
  - **Why the literal can't simply own `lbl_8027A4A8`:** that address sits inside the shared,
    densely packed `auto_03` rodata pool (`0x8027A33C..0x8027A4D8`, 82 `lbl_8027A4*` labels).
    Carving `0x8027A4A8..0x8027A4AC` out for this unit would fracture the pool and change the
    linked DOL (SHA gate). Only `fn_80175754.o` references these two constants, so an ownership
    transfer is *semantically* safe but still requires editing/regenerating the shared pool —
    high risk to the `build.sha1` gate. Left as-is (extern const, DOL-safe).
  - Minor: ours emits one extra `li r3,0` (the 0x84C early-return does not tail-merge with the
    climber-fail return the way retail's single `0x11c` block does) and lacks retail's
    `addi r11,r31,72` position base for the delta (ours uses direct offsets). These trade off
    against the f30 pair, so the net is +2.

- 2026-12-21: **MATCHED 136/136**, DOL SHA-1 OK, 0 asm. Six changes from the 552/544 source:
  1. Literals `0.0f` / `0.5f` plus the split `.rodata 0x8027A4A8-0x8027A4B0`. The pool "blocker"
     was wrong: the range is 8-aligned at both ends, no other object references it, and dtk
     re-splits the auto pool around it.
  2. `-mps-float`: retail's frame is 72 against 64, i.e. 8 bytes extra for the one saved FPR.
  3. `state == 42 || field_84C != 0` in one condition, so the early return shares the
     climber-failure `li r3,0`.
  4. `fn_801744CC` returns `vector3` by value, and the delta is an inline `operator-` on two named
     references (`grabPos` bound first, then `playerPos`). This gives both `addi` bases and the
     z/y/x load order.
  5. `int grabbed = 1` set before the climber moves (retail's early `li r28,1`).
  6. `CWallClimber::Move` returns `int`, not `void`. This puts the first `lfs f2` ahead of
     `lwz r3` (`void` leaves 6 diff lines at 128/136).

## Blockers

- None (resolved 2026-12-21). The original note is kept for reference:

- **rodata-pool-shared-constant**: matching requires the `0.0` Move argument to be
  rematerialised (literal), but its retail address `lbl_8027A4A8` is owned by the shared
  `auto_03` pool. Needs a rodata-pool reorganisation (risky for the DOL SHA) or an unknown
  allocation lever that forces a reload of an `extern const` across calls without a literal.
  Playbook anchor: compiler-lever-playbook row "Retail reloads a constant after a call or
  join; ours reuses a callee-saved FPR".

## Sources

- tools/ref/vexx_ps2/XXXX_123.45_PS2 (PS2 symbol table; GrabCliff @ 0x00170FE0).
- analysis-notes/runs/ps2-gc-function-matches.tsv (helper names: fn_80188234=JinxCanStandHere,
  fn_801EE5A4=CanIGrabAWall, fn_801E968C=CWallClimber::Start, fn_801E8C94=CWallClimber::Move,
  fn_801744CC=GetPositionBetweenClimbers).
- analysis-notes/units/wallinfrontofplayer_13cplayerobjectcfrc10ccollision/index.md (own-rodata
  literal precedent).