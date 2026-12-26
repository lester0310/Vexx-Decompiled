---
unit: game/auto_spin
symbol: Update__9CAutoSpinFR6CActorfRC7vector3
status: matched
score: 688/688
updated: 2026-12-23
---

# auto_spin

## Summary

`CAutoSpin`: turns an actor by itself, so that it faces, pitches, rolls or banks with its movement. Five functions, exact. Split
from `collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-23: matched, 688/688 (DOL SHA-1 OK). Update went from 480 different lines to 0. What mattered: (1) `switch
  (m_pitch.Kind())` with inline accessors for the speed and the maximum: `gcse` puts the address of the mode at the end of the
  block, after the compare, where retail has it; a `const CMode&` before the switch puts it before the compare. (2) Constants
  written where they are used: a `const float` at the top of the function shares its address through `gcse` and changes the
  registers of the first vector copy. (3) The owner pointer `m_tumbling.Get()` in the accessors, `SetSpin()` on the actor, and the
  velocity computed before the speed is read. (4) The zeros at 8026BA54 and 8026BA58 are literals of the constructor and of
  ParseProperty, not externals. The zero at 8026BA50 is not read by any function here.

The source file was `auto_spin.cpp` until 2026-12-26; it is `AutoSpin.cpp` now.
