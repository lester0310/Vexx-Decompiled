---
unit: game/scene_particles_link_events_suite
symbol: scene_particles_link_events_suite
status: pending
score: 305/467
updated: 2026-12-23
levers: []
---

# scene_particles_link_events_suite

## Summary

Particle container, precache, links and link events (0x80052C50-0x8006C578). The suite holds many original files, so splitting by file is the route to promotion. The score above is the suite
source in the build. The sources below are written but not split and not in `configure.py`, so they do not count yet.

## New sources, compared with the retail suite object (2026-12-23)

CONST means equal except that constants are addressed through the new file's own `.rodata`, which a split should fix.
Measure again with `python3 tools/diff/range_check.py <suite> src/game/<source>.cpp -mps-float`. It also compares the constants' values. The notes call an earlier copy of it `rangecheck.py`.

| Source in `src/game/` | Exact | CONST | Not exact | Details |
|---|---|---|---|---|
| level_fragments, link, link_cause, link_conditional, link_event, particle_container, post_effect_link_events, pre_cache_manager, predefined_link_causes | 104 | 1 | 55 | [note](2026-12-23-particles_front.md) |
| link_events_tail | 77 | 20 | 2 | [note](2026-12-23-particles_tail.md) |

`link_events_tail` and `link_events_part2` (next suite) are two parts of one original file: join them when both suites are split. Not covered: 0x8005BD80-0x80065FE8.

## Attempts

- 2026-12-23: ten agents wrote the sources above, one address range each, until the usage limit stopped them. Suite score by `verify_unit.py --all`: 305/467.
