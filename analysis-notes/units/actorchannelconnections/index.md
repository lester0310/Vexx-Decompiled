---
unit: game/actor_channel_connections
symbol: fn_800FE04C
status: matched
score: 2/2
updated: 2026-12-22
---

# actor_channel_connections

## Summary

Constructor and destructor of CActorChannelConnections (0x800FE04C-0x800FE158). Split from
`collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-22: matched, 2/2 (DOL SHA-1 OK). A long mangled name with `<` in an `__asm__` label makes the assembler stop without a
  message or an object; such names go through `tools/sym_fixups.json`.

The source file was `actor_channel_connections.cpp` until 2026-12-26; it is `ActorChannelConnections.cpp` now.
