---
unit: player_claw_slash
status: matched
score: 1/1
updated: 2026-12-24
---

# player_claw_slash

`fn_80180660`: what the action button does in each state. PS2 name suggestion (high): `AttemptToHandleActionButtonPress`; the unit name is historical. Owns `.rodata` 0x8027BEC8-0x8027BEE8 and `.bss`
0x8031D138-0x8031D140 (the local static `rangeSquared`).

## Attempts

- 2026-12-24: 1/1, promoted, with one approved exception (below). Free slot: a plain `for` with `break` and a pointer. Slot start: a method, `used` last. Distance: `other->Position().DistanceSquared(self->Position())`.
  Air attack: written in the case, because retail jumps straight out of the switch when the timer runs.

## Exception: a value that nothing reads (`phase` in case 85)

Approved on 2026-12-24 by the coordinating session (delegated approval), same kind as `light_manager`.

1. **Levers tested.** Without the value: 524/524 instructions in the same order, 8 of them with r10 and r11 exchanged. The cause is known: retail's register copy of the animation pointer is used up to case 85 and not after it,
   so the last read that partial redundancy elimination saw stands in case 85, after the phase test. Tested without the value: the phase in a local (8 lines), by reference (13), through `Max` (15), one function for cases 85 and 92 with a
   test of the state (22), `SetState` only for another state (22), a phase interval with an open end (24, or 84 in all cases), three forms of the attack state (13, 18, 38), a plain read at each of the nine places, and an extra read at the
   start of cases 60, 72, 85, 92, 25 and 38 (none changes the registers). With the value: 0 lines.
2. **Earlier approvals.** `light_manager` (`pairs`, a counter that nothing reads), `swoosh` and `skeleton_stream` (blocks without effect), `GC_Input` (trace of a removed call). This one is the smallest: one local.
3. **Effect.** The function handles the action button. The value is the phase of the animation, read again when the claw attack starts, and produces no instruction. What it was for is unknown. A port can drop it.
