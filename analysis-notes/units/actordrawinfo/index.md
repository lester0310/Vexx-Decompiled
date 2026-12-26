---
unit: game/actor_draw_info_part
symbol: fn_800FE158
status: matched
score: 8/8
updated: 2026-12-22
---

# actor_draw_info_part

## Summary

CActorDrawInfo (0x800FE158-0x800FE340). Split from `collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-22: matched, 8/8 (DOL SHA-1 OK). The two copied words are a small struct. `new` keeps its pointer in a saved register
  before the constructor call when the class has an inline constructor that calls the out-of-line one of its base.

The source file was `actor_draw_info_part.cpp` until 2026-12-26; it is `ActorDrawInfo.cpp` now.
