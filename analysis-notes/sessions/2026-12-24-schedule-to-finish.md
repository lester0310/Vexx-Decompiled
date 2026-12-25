# Schedule to finish the project (started 2026-12-24)

A scheduled round takes the next open item, works in small verified steps, lands each one on local `main` and updates this file.
Stop at 95% of the 5-hour limit or 90% of the weekly limit. The project owner pushes.

| # | Item | State |
|---|---|---|
| 1 | Connect the written files that no unit used (`game_controllers` ... `material_manager`) | done 2026-12-24 |
| 2 | Twins: `python3 tools/search/find_twins.py` | open |
| 3 | Near matches (fewer than 30 instructions differ) in the split units and the engine suites | open |
| 4 | Small functions without a body (200 bytes or less), suite by suite: scene, yabu, world_combat_tail | open |
| 5 | Medium functions (up to 800 bytes): actor_hierarchy (99), scene_particles (94), scene_level (67), world_combat_tail (65) | open |
| 6 | Large functions (over 800 bytes, about 120), `load_particle` 12.6 KB, `portal` 7.2 KB, `skeleton` 7 KB | open |
| 7 | Make the units complete: own constants, type information, link order | open, run after each unit reaches all functions |
| 8 | The old hard near matches (`fn_801E87E0`, `fn_801F2008`, `fn_801C0E5C`, `fn_801C1AE8`, ...) | last |

## Areas and branches (started 2026-12-24, 16:55)

Eight agents, each in its own work tree `m_<name>` with branch `match/<name>`: actor_a (`actor_collision_response`), actor_b (`actor_hierarchy_behavior_suite`, `actor_grid_setup`),
actor_c (`actor_grid_and_links`), level (`history` ... `scene_level_management_suite`), links (`link` ... `material_manager`), events (`link_event_parameters`,
`scene_particles_link_events_suite`), effects (`world_effects_front`), combat (`enemies_world_combat_tail`).
Without an agent: `scene_paths_physics_suite`, `scene_post_processing_sounds_suite`, `engine_audio_render_context_suite`, `load_particle`, `portal`, `skeleton`, `shimmer_effect_draw`, `font`.
Measured cost: about 3 KB of matched code for 1% of a 5-hour window (Max plan, 2x period).

## Plan of the project owner (2026-12-24, evening)

1. Now: as much quick progress as possible. Leave a function after about 3 failed forms and write down what was tried.
2. Then the Fable model takes the most difficult functions. Start from the near matches in [open-functions.md](open-functions.md)
   (refresh with `python3 tools/match/open_list.py`), the unit's `index.md` and the playbook. The agent guide has the method and the three checks.
3. Fable also reviews every exception, to make sure that there is no way around it: [2026-12-24-exception-review.md](2026-12-24-exception-review.md).
   Until then, new exceptions that rest on a guess stay out of the source and go to part B of that list.
