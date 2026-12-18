# Paired-Single (`-mps-float`) Units Tracker

Tracks all `NonMatching` units whose retail `.o` slices contain GameCube paired-single instructions (`psq_*` / `ps_*`) and need `extra_cflags=["-mps-float"]` in `configure.py`.

## Status Legend
- `[ ]` Not started
- `[~]` In progress
- `[x]` Matched & promoted (`Object(Matching, ..., extra_cflags=["-mps-float"])`)

---

## Single-Function Units (11)

| Status | Unit | Size | PS Insns | `-mps-float` in `configure.py` | Notes |
| --- | --- | --- | --- | --- | --- |
| `[~]` | `game/fn_8018afb4` | 500 B | 12 | Added (NonMatching) | Twin with `fn_8018c828`; `98/125` (`500/500 B`, 3 FPR swaps) |
| `[~]` | `game/fn_8018c828` | 500 B | 12 | Added (NonMatching) | Twin with `fn_8018afb4`; `98/125` (`500/500 B`, 3 FPR swaps) |
| `[x]` | `game/player_damage_burn` | 692 B | 9 | Added | `173/173` `OK`, `0 asm`, DOL `OK` (with `.rodata` split) |
| `[x]` | `game/player_damage_electric` | 692 B | 9 | Added | `173/173` `OK`, `0 asm`, DOL `OK` (with `.rodata` split) |
| `[x]` | `game/player_damage_flinch` | 1092 B | 10 | Added | `273/273` `OK`, `0 asm`, DOL `OK` (with `.rodata` split; engine `InvertSRT`) |
| `[x]` | `game/player_health_drain` | 1440 B | 12 | Added | `360/360` `OK`, `0 asm`, DOL `OK` (`.rodata` split, const-local pool order, engine `RotateY`) |
| `[x]` | `game/player_damage_hazard` | 2768 B | 33 | Added | `692/692` `OK`, `0 asm`, DOL `OK` (`.rodata` split, inline `PreTransform` wrapper, GCSE hash-table size, `x_sincos` fixup) |
| `[x]` | `game/fn_8018ca1c` | 3024 B | 18 | Added | `756/756` `OK`, `0 asm`, DOL `OK` (`.rodata` split, GCSE hash-table size lever) |
| `[~]` | `game/player_interact_switch` | 4444 B | 23 | Blocked: 970/1111, exact size; `.rodata` pad needs a TU merge with `player_carry_align` | [notes](../units/player_interact_switch/index.md) |
| `[x]` | `game/fn_8018b1a8` | 5760 B | 33 | Added | `1440/1440` `OK`, `0 asm`, DOL `OK` (`.rodata` split, engine inlines, shared `S` in Normalize) |
| `[ ]` | `game/fn_8018d5ec` | 6324 B | 43 | Pending | Partially reconstructed (`5680/6324`) |

## Multi-Function / Suite Units (14)

| Status | Unit | Functions | PS Insns | `-mps-float` in `configure.py` | Notes |
| --- | --- | --- | --- | --- | --- |
| `[ ]` | `game/post_processing_effects` | 9/42 ok | 20 | Pending | Inline asm (`muls0/madds=0, ps_other=12`) — likely no `-mps-float` |
| `[ ]` | `game/hud_ui_overlay_suite` | 0/43 ok | 10 | Pending | True `-mps-float` (`muls0/madds=24`) |
| `[ ]` | `game/enemies_mascot_player_climb` | 1/50 ok | 23 | Pending | True `-mps-float` (`muls0/madds=48`) |
| `[ ]` | `game/particle_effects_simulation` | 1/29 ok | 859 | Pending | Inline asm (`muls0/madds=0, psq_u=234, quant=432`) — NOT `-mps-float` |
| `[ ]` | `game/stl_containers_debug_tail` | 5/115 ok | 12 | Pending | True `-mps-float` (`muls0/madds=24`) |
| `[ ]` | `game/platform_boot_hardware_init_suite` | ?/122 | 24 | Pending | `muls0/madds=0, psq_0=64` — likely inline asm / PS memcpy |
| `[ ]` | `game/enemies_world_combat_tail` | 20/240 ok | 99 | Pending | Mixed (`muls0/madds=260` + `psq_u=29, quant=35`) |
| `[ ]` | `game/actor_spatial_grid_morph_suite` | 13/286 ok | 33 | Pending | True `-mps-float` (`muls0/madds=72`) |
| `[ ]` | `game/actor_skeletal_anim_tail_suite` | 22/286 ok | 30 | Pending | Quantized (`muls0/madds=72, psq_0=0, quant=36`) |
| `[ ]` | `game/engine_audio_render_context_suite` | 22/294 ok | 11 | Pending | True `-mps-float` (`muls0/madds=24`) |
| `[ ]` | `game/fog_debug_fonts_spatial_trees_suite` | 3/350 ok | 33 | Pending | Mixed (`muls0/madds=24, ps_other=23`) |
| `[ ]` | `game/actor_hierarchy_behavior_suite` | 14/355 ok | 18 | Pending | True `-mps-float` (`muls0/madds=48`) |
| `[ ]` | `game/platform_gx_pipeline_hal_suite` | 1/359 ok | 45 | Pending | Mixed (`muls0/madds=27, ps_other=17`) |
| `[ ]` | `game/platform_game_main_loop_suite` | 21/359 ok | 26 | Pending | `muls0/madds=0, psq_0=64` — likely inline asm / PS memcpy |
