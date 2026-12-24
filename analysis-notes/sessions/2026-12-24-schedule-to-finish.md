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
