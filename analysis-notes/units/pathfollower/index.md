---
unit: game/path_followers
symbol: fn_8010F3C0
status: matched
score: 40/40
updated: 2026-12-23
---

# path_followers

## Summary

CPathFollower and CPrecisePathFollower move an actor along a path. Built with -mps-float. Text 0x8010F3C0-0x8011157C, .rodata
0x8026CAF8-0x8026CCC0. Split from `collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-23: matched, 40/40 (DOL SHA-1 OK).

The source file was `path_followers.cpp` until 2026-12-26; it is `PathFollower.cpp` now.
- 2026-12-26: the file owns more of its data: .rodata 0x8026CA84-0x8026CCC0 (was 0x8026CAF8-0x8026CCC0). `verify_unit.py` -> 40/40 functions, `main.dol` identical.
