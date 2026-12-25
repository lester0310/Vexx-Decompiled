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
- 2026-12-24: split. These files have their own units now, checked by `verify_unit.py` and the report: level_fragments, particle_container, pre_cache_manager, link, link_cause, link_conditional, link_event, post_effect_link_events, predefined_link_causes (0x80052C50-0x8005BD80); link_events_tail (0x8006AFA8-0x8006C578). This unit keeps the rest.
  `post_effect_link_events` 43/43 and `link_events_tail` 92/92: they need their own type information and constants before they can be complete. `link_events_tail.cpp` also holds 5 exact functions of the range that stayed here (`range_check.py` lists them).
- 2026-12-24: this unit is now 0x80063790-0x8006AFA8. All 44 functions have the retail instructions by `tools/match/check.py` (1 before), and 74 float constants have the retail values. The 7 functions of the range that
  `link_events_tail.cpp` held moved here (`link_events_tail` stays 92/92). Last ones: `fn_80066DE4` (one variable shared by the pointer tests, also for the point number) and `fn_800644D0` (an
  inline function that assigns one vector to another by reference). Still to do before promotion: own constants, strings and type information.
- 2026-12-24: complete, 44/44. Owns `.rodata` 0x8025DFB8-0x80260620, with the property tables and strings of the inline functions that are in `link_events_tail` and
  `link_events_part2` (one original file). 1.0 at 0x80260620 is read through its label, because the section must end at a multiple of 8.
