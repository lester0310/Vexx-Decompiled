---
unit: game/behaviour
symbol: fn_80100604
status: matched
score: 13/13
updated: 2026-12-23
---

# behaviour

## Summary

`CBehaviour`: something that an actor does for some time. Seven small functions, exact. Split from
`collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-23: matched, 13/13 (DOL SHA-1 OK). The table of virtual functions stays in `.data` of the suite: `#pragma interface` in
  the header makes it external.
