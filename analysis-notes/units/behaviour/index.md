# Behaviour

- **Source:** `src/game/Behaviour.cpp`, with `behaviour.hpp`. INFERRED: the file name, from the class.
- **Range:** 0x80100604-0x801008C4, 12 functions; `.rodata` 0x8026BAA8-0x8026BAAC
- **Status:** Matching, 12/12

## Summary

`CBehaviour`: something that an actor does for some time. `CBehaviours`: the behaviours of one actor.

## Attempts

- 2026-12-23: both parts matched as two units, split from `collision_channels_actor_physics_suite`. The table of virtual functions is not in this file: `#pragma interface` in
  the header makes it external. History of the second part: [`2026-12-23-behaviours.md`](2026-12-23-behaviours.md).
- 2026-12-26: joined, 12/12 with `-mps-float`. Evidence for one file: the two classes are neighbours in both builds and have one block of x_debug strings (0x8026BA60).
  The strings are not in the source. An unread constant of `auto_spin` (0x8026BA5C) stands directly before them, and dtk does not accept 4 bytes without an owner at that place.
