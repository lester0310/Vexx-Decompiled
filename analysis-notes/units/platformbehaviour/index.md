---
unit: game/platform_behaviour
symbol: Update__Q218CPlatformBehaviour8CSagInfoFff
status: matched
score: 15/15
updated: 2026-12-23
---

# platform_behaviour

## Summary

CPlatformBehaviour: platforms that sag, tip, move or disappear with passengers. Built with -mps-float. Text
0x8011157C-0x80112A78, .rodata 0x8026CD30-0x8026D0E0. It became a unit of its own when `move_behaviour` and `path_followers` left the middle of
`collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-23: first source for all 15 functions, NonMatching. ObjDiff: 10/15 functions, 92.5%. `verify_unit.py --all`: 4/15, in part because
  the unit has no .rodata range yet. The compiled .rodata (0x3B0 bytes, relocated words not compared) is equal to retail at
  0x8026CD30-0x8026D0E0, so that is the range to add. Sizes differ in the update of CTipInfo (784/792), `Update` (884/852) and `fn_80112290` (524/512).
- 2026-12-23: matched, 15/15 (DOL SHA-1 OK). The .rodata range alone gave 10/15. Then:
  - Constructor: `m_delay` is the last store of both info classes, `m_isHidden` the last of the integers, and `m_vector20` is cleared
    x, y, z while the other vectors are set z, y, x (see the lever about the last store in the playbook).
  - `CTipInfo::Update`: the test after the step uses the position before the step (`oldPosition * m_position <= 0`), not the target. The
    first source had this wrong. `isSameSide` is computed before the speed is cleared.
  - `Update`: the force across the arm is a variable of its own, `scale` is a reference made after the arm, and the tests of the two tip
    types are inline functions of the behaviour, not of the info.
  - `fn_80112290`: the box has no constructor; both corners are set in the function through references to center and size. The sphere is
    set by an inline function that takes the center by reference.
  - `DoDisembarkationResponse`: three spellings of the path follower accessor (`CheckedPathFollower`, `NestedCheckedPathFollower`, `PathFollower`).

The source file was `platform_behaviour.cpp` until 2026-12-26; it is `PlatformBehaviour.cpp` now.
