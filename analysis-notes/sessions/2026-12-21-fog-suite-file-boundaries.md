# Splitting fog_debug_fonts_spatial_trees_suite into its source files

`fog_debug_fonts_spatial_trees_suite` (0x801236B8-0x8013890C, 350 functions) was 37 files' worth of code in one unit.
It is now 37 units, 25 of them promoted, 314/350 functions strict.

## How the boundaries were found

- Every original file in this range has one copy of the `x_debug.hpp` path string and "OS HALTED in DebugHalt()"
  near the start of its `.rodata`. Counting those pairs gives the number of files in each stretch.
- Files that include the resource header also carry "Blocking on an async load for CRC=%x." later in their constants.
- `.ctors` entries point at each file's static constructor, which sits at the end of its `.text`. They end files after
  `fn_80123AB8`/`fn_80123AE4`, `fn_8012400C`, `fn_801240C0`, `fn_80129BA4` and `fn_801368C0`.

**What is inferred.** The number of files comes from the constants. Where neighbouring functions use no constants, the exact
edge was chosen by class (for example `CAnimLink` was put with `random_pick_anim_link`). File names are descriptive, not original.

## Files

| File | Functions | Strict | State |
|---|---|---|---|
| `debug_stat_counters` | 0x801236B8-0x80123B10 | 3/3 | Matching |
| `game_language_settings` | 0x80123B10-0x80124038 | 6/6 | matched |
| `engine_static_init_80124038` | 0x80124038-0x801240EC | 2/2 | Matching |
| `vertex_format_setup` | 0x801240EC-0x80124384 | 4/4 | Matching |
| `text_fonts` | 0x80124384-0x80124704 | 5/5 | Matching |
| `debug_line_segments` | 0x80124704-0x80125B3C | 8/8 | Matching |
| `fog` | 0x80125B3C-0x8012658C | 22/22 | matched 2026-12-22 |
| `actor_instance_values` | 0x8012658C-0x80126960 | 8/8 | Matching |
| `tree_file` | 0x80126960-0x80126BEC | 3/3 | Matching |
| `actor_tree` | 0x80126BEC-0x80127114 | 11/11 | matched 2026-12-22 |
| `hot_points` | 0x80127114-0x8012757C | 9/9 | Matching |
| `material_changes` | 0x8012757C-0x801275B8 | 1/1 | Matching |
| `material_list` | 0x801275B8-0x80127848 | 5/5 | Matching |
| `performance` | 0x80127848-0x80129BD0 | 21/21 | matched |
| `tumbling_physics` | 0x80129BD0-0x8012A600 | 7/7 | matched 2026-12-22 |
| `floating_physics` | 0x8012A600-0x8012A6E8 | 3/3 | Matching |
| `effect` | 0x8012A6E8-0x8012AEDC | 4/4 | matched 2026-12-22 |
| `particle_emitter_base` | 0x8012AEDC-0x8012B0B4 | 4/4 | Matching |
| `emit_simple` | 0x8012B0B4-0x8012BD28 | 13/13 | Matching |
| `particle_stat_buffer` | 0x8012BD28-0x8012BD70 | 1/1 | Matching |
| `spawn_particle_params` | 0x8012BD70-0x8012BDEC | 1/1 | Matching |
| `defragging_memory_manager` | 0x8012BDEC-0x8012CC34 | 14/14 | Matching |
| `aux_defragging_memory_manager` | 0x8012CC34-0x8012D97C | 18/18 | Matching |
| `aux_memory_test` | 0x8012D97C-0x8012D9A4 | 1/1 | Matching |
| `compiled_text_part` | 0x8012D9A4-0x8012E68C | 18/18 | Matching |
| `text_file_properties` | 0x8012E68C-0x8012E87C | 6/6 | Matching |
| `text_value_parsing` | 0x8012E87C-0x8012ECCC | 3/3 | Matching |
| `render_counter` | 0x8012ECCC-0x8012ECDC | 1/1 | Matching |
| `sphere_zero` | 0x8012ECDC-0x8012ECF8 | 1/1 | Matching |
| `named_item_search_tree` | 0x8012ECF8-0x8012F758 | 12/12 | Matching |
| `screen_sprite` | 0x8012F758-0x8013031C | 15/15 | matched 2026-12-22 |
| `random_pick_anim_link` | 0x8013031C-0x80130958 | 14/14 | matched 2026-12-22 |
| `box_collision_part` | 0x80130958-0x80131610 | 9/9 | matched 2026-12-21 |
| `x_bitmap` | 0x80131610-0x801347B0 | 34/34 | matched 2026-12-21 |
| `x_init` | 0x801347B0-0x80134800 | 2/2 | Matching |
| `x_math` | 0x80134800-0x801368EC | 31/31 | matched 2026-12-22 |
| `x_memory_heap` | 0x801368EC-0x8013890C | 30/30 | matched 2026-12-22 |

Files own only the constants their functions use; the shared header strings stay in the auto-generated data.
Three oversized auto-detected symbols (`lbl_8026EA20`, `lbl_8026FDB4`, `lbl_8026FF14`) were cut to their real size in `symbols.txt`.

## Volatile casts removed (2026-12-22)

Eight matched units used `volatile` casts to force an instruction order: `text_fonts`, `actor_tree`, `hot_points`,
`emit_simple`, `defragging_memory_manager`, `aux_defragging_memory_manager`, `screen_sprite` and `x_bitmap`. All casts
are gone and all functions still match. Real members in natural order, `x_std::vector` accessors and a structured retry
loop replaced them. The casts in `defragging_memory_manager` and `x_bitmap` had no effect. `x_memory_heap` keeps one
`volatile`: the Dolphin SDK declares its heap handle that way.
