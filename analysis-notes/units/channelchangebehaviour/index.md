---
unit: game/channel_change_behaviour
symbol: fn_80101750
status: matched
score: 363/363
updated: 2026-12-23
---

# channel_change_behaviour

## Summary

`CChannelChangeBehaviour`: changes one channel (a number such as an angle or a size) of an actor over time. Eight functions,
exact. Split from `collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-23: matched, 363/363 (DOL SHA-1 OK). The frame of Update was 48 bytes too small without `-mps-float` (six saved float
  registers). The constructor needed `0.0f` literals in the initializer list of `CChangeInfo`: a zero that is passed as a
  parameter is loaded too early. The unit owns its property table and strings.

The source file was `channel_change_behaviour.cpp` until 2026-12-26; it is `ChannelChangeBehaviour.cpp` now.
- 2026-12-26: The class and its nested Info class are shared (own header, behaviour.hpp); the compiler writes the method table (88 bytes, unit ChannelChangeBehaviour_table). All functions stay exact.
