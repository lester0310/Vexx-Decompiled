---
unit: game/platform_behaviour
symbol: Update__Q218CPlatformBehaviour8CSagInfoFff
status: pending
score: 4/15
updated: 2026-12-23
---

# platform_behaviour

## Summary

CPlatformBehaviour: platforms that sag, tip, move or disappear with passengers. Built with -mps-float. Text
0x8011157C-0x80112A78. It became a unit of its own when `move_behaviour` and `path_followers` left the middle of
`collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-23: first source for all 15 functions, NonMatching. ObjDiff: 10/15 functions, 92.5%. `verify_unit.py --all`: 4/15, in part because
  the unit has no .rodata range yet. The compiled .rodata (0x3B0 bytes, relocated words not compared) is equal to retail at
  0x8026CD30-0x8026D0E0, so that is the range to add. Sizes differ in the update of CTipInfo (784/792), `Update` (884/852) and `fn_80112290` (524/512).
