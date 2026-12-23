---
unit: game/behaviours
symbol: fn_801007F4
status: matched
score: 52/52
updated: 2026-12-23
---

# behaviours

## Summary

`CBehaviours`: the behaviours of an actor. Five functions, exact. Split from `collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-23: matched, 52/52 (DOL SHA-1 OK). An earlier draft had an unused iterator to make the frame 8 bytes larger. It was not
  needed: `-mps-float` reserves those 8 bytes for the saved float register.
