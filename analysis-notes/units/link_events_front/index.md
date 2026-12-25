---
unit: game/link_events_front
symbol: link_events_front
status: matched
score: 10/10
updated: 2026-12-24
levers: []
---

# link_events_front

## Summary

The first link events (timer, sound, mode, counter, time of day, channel), 0x800614B8-0x80063790. Owns .rodata 0x8025D470-0x8025DFB8.

## Attempts

- 2026-12-24: 10/10, complete. Split from `link_event_parameters`. The original file goes on in `scene_particles_link_events_suite` (.rodata from 0x8025DFB8), so the tables and strings here are also read by that unit, `link_events_part2` and `link_events_tail`.
- `fn_800614B8`: retail has 0.0001 before 0.0. `const float shortest = 0.0001f;` at the start and `float(shortest)` at each call give that order; without the conversion the calls share one stack slot (17 different).
- A string constant that must not be written twice is passed as `&label[0]`.

## Blockers

- None.
