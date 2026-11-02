#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "GJXP51",  # 0
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-1"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.0"
config.objdiff_tag = "v3.5.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.0"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]

ldscript_path = Path("config") / config.version / "ldscript.ld"
config.ldflags = ["-T", str(ldscript_path)]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-O2",
    # "-Wall",
    "-I include",
    "-I src",
    "-I src/Speed/GameCube/bWare/GameCube/dolphinsdk/include",
    "-I include/libc",
    "-DTARGET_GC",
    f"-I build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    #"-use_lmw_stmw on",
    #"-str reuse,pool,readonly",
    #"-gccinc",
    #"-common off",
    #"-inline auto",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
]

cflags_game = [
    *cflags_base,
    "-O2",
    "-G0",
]
config.extra_clang_flags = [
    "-std=gnu++98",
]
config.linker_version = "ProDG/3.9.3"


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "toolchain_version": "ProDG/3.9.3",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": objects,
    }


# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "toolchain_version": "ProDG/3.9.3",
        "cflags": cflags_rel,
        "progress_category": "game",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    {
        "lib": "Runtime.PPCEABI.H",
        "toolchain_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(NonMatching, "Runtime.PPCEABI.H/global_destructor_chain.c"),
            Object(NonMatching, "Runtime.PPCEABI.H/__init_cpp_exceptions.cpp"),
        ],
    },
    {
        "lib": "game",
        "toolchain_version": config.linker_version,
        "cflags": cflags_game,
        "progress_category": "game",  # str | List[str]
        "objects": [
            Object(Matching, "game/x_SetPrintHandlers.cpp"),
            Object(Matching, "game/GC_MemoryUnit.cpp"),
            Object(Matching, "game/VRAM_GetRenderTargetSuggestedHeight.cpp"),
            Object(Matching, "game/SetZLimits.cpp"),
            Object(Matching, "game/view.cpp"),
            Object(Matching, "game/view_accessors.cpp"),
            Object(Matching, "game/view_core.cpp"),
            Object(Matching, "game/view_convert_point.cpp"),
            Object(NonMatching, "game/view_rotations.cpp"),
            Object(NonMatching, "game/view_matrix.cpp"),
            Object(NonMatching, "game/view_projection.cpp"),
            Object(NonMatching, "game/view_planes.cpp"),
            Object(NonMatching, "game/view_ray.cpp"),
            Object(NonMatching, "game/view_edges.cpp"),
            Object(NonMatching, "game/view_culling.cpp"),
            Object(NonMatching, "game/view_poly_culling.cpp"),
            Object(NonMatching, "game/view_bbox_culling.cpp"),
            Object(NonMatching, "game/view_lookat.cpp"),
            Object(NonMatching, "game/fullscreen_effects.cpp"),
            Object(NonMatching, "game/engine_states.cpp"),
            Object(NonMatching, "game/snapshot_effect.cpp"),
            Object(NonMatching, "game/x_string_assign.cpp"),
            Object(NonMatching, "game/x_string_ctors.cpp"),
            Object(NonMatching, "game/x_string_resize_raw.cpp"),
            Object(NonMatching, "game/x_strings.cpp"),
            Object(NonMatching, "game/sys_init.cpp"),
            Object(NonMatching, "game/audio_aaa.cpp"),
            Object(NonMatching, "game/audio_init.cpp"),
            Object(NonMatching, "game/audio_update.cpp"),
            Object(NonMatching, "game/audio_tick.cpp"),
            Object(NonMatching, "game/audio_dma.cpp"),
            Object(NonMatching, "game/audio_channel_clear.cpp"),
            Object(NonMatching, "game/audio_voice_alloc.cpp"),
            Object(NonMatching, "game/audio_voice_ctrl.cpp"),
            Object(NonMatching, "game/audio_mixer.cpp"),
            Object(NonMatching, "game/audio_stream.cpp"),
            Object(NonMatching, "game/audio_channel_status.cpp"),
            Object(NonMatching, "game/audio_channel_volume.cpp"),
            Object(NonMatching, "game/audio_channel_pan.cpp"),
            Object(NonMatching, "game/audio_channel_fx.cpp"),
            Object(NonMatching, "game/audio_channel_params.cpp"),
            Object(NonMatching, "game/audio_dsp_cmd.cpp"),
            Object(NonMatching, "game/audio_dsp_exec.cpp"),
            Object(NonMatching, "game/audio_dsp_mailbox.cpp"),
            Object(NonMatching, "game/audio_surround_matrix.cpp"),
            Object(NonMatching, "game/audio_surround_filter.cpp"),
            Object(NonMatching, "game/audio_surround_delay.cpp"),
            Object(NonMatching, "game/audio_surround_mix.cpp"),
            Object(NonMatching, "game/audio_hw_ctrl.cpp"),
            Object(NonMatching, "game/audio_hw_status.cpp"),
            Object(NonMatching, "game/audio_hw_init.cpp"),
            Object(NonMatching, "game/audio_hw_irq.cpp"),
            Object(NonMatching, "game/audio_hw_dma.cpp"),
            Object(NonMatching, "game/audio_hw_reset.cpp"),
            Object(NonMatching, "game/audio_hw_voice.cpp"),
            Object(NonMatching, "game/GC_DVD.cpp"),
            Object(Matching, "game/GC_DVD_tail.cpp"),
            Object(NonMatching, "game/video_init.cpp"),
            Object(NonMatching, "game/video_update_time.cpp"),
            Object(NonMatching, "game/video_page_flip.cpp"),
            Object(Matching, "game/GC_Video.cpp"),
            Object(NonMatching, "game/GC_VRAM.cpp"),
            Object(Matching, "game/VRAM_GetRenderTargetSuggestedWidth.cpp"),
            Object(Matching, "game/VRAM_UnRegisterRenderTarget.cpp"),
            Object(NonMatching, "game/accum_timer.cpp"),
            Object(Matching, "game/INPUTQ.cpp"),
            Object(NonMatching, "game/smem.cpp"),
            Object(NonMatching, "game/text_console.cpp"),
            Object(Matching, "game/AudioInstance.cpp"),
            Object(NonMatching, "game/actor_physics_tumbling.cpp"),
            Object(NonMatching, "game/actor_physics.cpp"),
            Object(NonMatching, "game/actor_associates.cpp"),
            Object(NonMatching, "game/actor_specialties.cpp"),
            Object(NonMatching, "game/actor_physics_floating.cpp"),
            Object(NonMatching, "game/actor_draw_info.cpp"),
            Object(NonMatching, "game/actor_health_info.cpp"),
            Object(NonMatching, "game/actor_alpha.cpp"),
            Object(NonMatching, "game/actor_set_alpha.cpp"),
            Object(NonMatching, "game/actor_gravity.cpp"),
            Object(NonMatching, "game/actor_damaged.cpp"),
            Object(NonMatching, "game/actor_tracking.cpp"),
            Object(NonMatching, "game/actor_draw_dist.cpp"),
            Object(NonMatching, "game/actor_max_draw_dist.cpp"),
            Object(NonMatching, "game/actor_type_info.cpp"),
            Object(NonMatching, "game/actor_class_name.cpp"),
                        Object(NonMatching, "game/player_attack_combo1.cpp"),
            Object(NonMatching, "game/player_attack_combo2.cpp"),
            Object(NonMatching, "game/player_claw_damage.cpp"),
            Object(NonMatching, "game/player_gauntlets.cpp"),
            Object(NonMatching, "game/player_claw_slash.cpp"),
            Object(NonMatching, "game/player_attack_recovery.cpp"),
            Object(NonMatching, "game/player_ground_pound.cpp"),
            Object(NonMatching, "game/player_pound_impact.cpp"),
            Object(NonMatching, "game/player_attack_air.cpp"),
            Object(NonMatching, "game/player_claw_spin.cpp"),
            Object(NonMatching, "game/player_spin_cutoff.cpp"),
            Object(NonMatching, "game/player_attack_knockback.cpp"),
            Object(NonMatching, "game/player_combo_counter.cpp"),
            Object(NonMatching, "game/player_uppercut.cpp"),
            Object(NonMatching, "game/player_dive_strike.cpp"),
            Object(NonMatching, "game/player_attack_release.cpp"),
                        Object(NonMatching, "game/player_portal_enter.cpp"),
            Object(NonMatching, "game/player_portal_teleport.cpp"),
            Object(NonMatching, "game/player_portal_check.cpp"),
            Object(NonMatching, "game/player_portal_cross.cpp"),
            Object(NonMatching, "game/player_carry_pickup.cpp"),
            Object(NonMatching, "game/player_carry_attach.cpp"),
            Object(NonMatching, "game/player_carry_hold.cpp"),
            Object(NonMatching, "game/player_carry_throw.cpp"),
            Object(NonMatching, "game/player_carry_drop.cpp"),
            Object(NonMatching, "game/player_carry_walk.cpp"),
            Object(NonMatching, "game/player_carry_throw_angle.cpp"),
            Object(NonMatching, "game/player_carry_release.cpp"),
            Object(NonMatching, "game/player_carry_weight.cpp"),
            Object(NonMatching, "game/player_carry_align.cpp"),
            Object(NonMatching, "game/player_interact_push.cpp"),
            Object(NonMatching, "game/player_interact_switch.cpp"),
                        Object(NonMatching, "game/player_damage_flinch.cpp"),
            Object(NonMatching, "game/player_damage_burn.cpp"),
            Object(NonMatching, "game/player_damage_electric.cpp"),
            Object(NonMatching, "game/player_damage_hazard.cpp"),
            Object(NonMatching, "game/player_health_drain.cpp"),
            Object(NonMatching, "game/player_health_heal.cpp"),
            Object(NonMatching, "game/player_invuln_timer.cpp"),
            Object(NonMatching, "game/player_respawn_point.cpp"),
            Object(NonMatching, "game/player_death_trigger.cpp"),
            Object(NonMatching, "game/player_death_sequence.cpp"),
            Object(NonMatching, "game/player_shadow_energy.cpp"),
            Object(NonMatching, "game/player_heart_absorb.cpp"),
            Object(NonMatching, "game/player_power_gauge.cpp"),
            Object(NonMatching, "game/player_suit_transform.cpp"),
            Object(NonMatching, "game/player_suit_revert.cpp"),
            Object(NonMatching, "game/player_suit_fx.cpp"),
            Object(NonMatching, "game/player_jump_transitions.cpp"),
            Object(NonMatching, "game/player_glide_landing.cpp"),
            Object(NonMatching, "game/player_glide_turning.cpp"),
            Object(NonMatching, "game/player_glide_velocity.cpp"),
            Object(NonMatching, "game/player_glide_movement.cpp"),
                                    Object(NonMatching, "game/hud_glyph_render.cpp"),
            Object(NonMatching, "game/hud_string_draw.cpp"),
            Object(NonMatching, "game/hud_fade_alpha.cpp"),
            Object(NonMatching, "game/hud_screen_bounds.cpp"),
            Object(NonMatching, "game/astani_font_metrics.cpp"),
            Object(NonMatching, "game/astani_decode_char.cpp"),
            Object(NonMatching, "game/astani_text_factory.cpp"),
            Object(NonMatching, "game/astani_text_ctor.cpp"),
            Object(NonMatching, "game/astani_char_spacing.cpp"),
            Object(NonMatching, "game/astani_line_wrap.cpp"),
            Object(NonMatching, "game/astani_scroll_offset.cpp"),
            Object(NonMatching, "game/astani_glyph_texture.cpp"),
            Object(NonMatching, "game/hud_meter_fill.cpp"),
            Object(NonMatching, "game/hud_meter_ticks.cpp"),
            Object(NonMatching, "game/hud_timer_digits.cpp"),
            Object(NonMatching, "game/hud_icon_render.cpp"),
            Object(NonMatching, "game/player_actor_query.cpp"),
            Object(NonMatching, "game/player_target_search.cpp"),
            Object(NonMatching, "game/player_vtable_dispatch.cpp"),
            Object(NonMatching, "game/player_cliff_detection.cpp"),
            Object(NonMatching, "game/player_region_exit.cpp"),
            Object(NonMatching, "game/player_cliff_shimmy.cpp"),
            Object(NonMatching, "game/player_camera_check.cpp"),
            Object(NonMatching, "game/player_cliff_recovery.cpp"),
            Object(NonMatching, "game/player_ledge_grab.cpp"),
            Object(NonMatching, "game/player_cliff_climb_up.cpp"),
            Object(NonMatching, "game/player_cliff_drop.cpp"),
            Object(NonMatching, "game/player_cliff_turn.cpp"),
            Object(NonMatching, "game/player_cliff_jump.cpp"),
            Object(NonMatching, "game/player_ledge_hop.cpp"),
            Object(NonMatching, "game/player_cliff_reach.cpp"),
            Object(NonMatching, "game/player_cliff_swing.cpp"),
            Object(NonMatching, "game/player_air_scale.cpp"),
            Object(NonMatching, "game/player_angle_smoothing.cpp"),
            Object(NonMatching, "game/player_action_value.cpp"),
            Object(NonMatching, "game/player_swim_input.cpp"),
                        Object(NonMatching, "game/player_swim_surface.cpp"),
            Object(NonMatching, "game/player_water_dampening.cpp"),
            Object(NonMatching, "game/player_swim_idle.cpp"),
            Object(NonMatching, "game/player_swim_dive.cpp"),
            Object(NonMatching, "game/player_water_impact.cpp"),
            Object(NonMatching, "game/player_swim_turn.cpp"),
            Object(NonMatching, "game/player_swim_stroke.cpp"),
            Object(NonMatching, "game/player_water_current.cpp"),
            Object(NonMatching, "game/player_water_buoyancy.cpp"),
            Object(NonMatching, "game/player_water_exit.cpp"),
            Object(NonMatching, "game/player_glide_roll.cpp"),
                        Object(NonMatching, "game/player_swim_drift.cpp"),
            Object(NonMatching, "game/player_swim_paddle.cpp"),
            Object(NonMatching, "game/player_swim_boost.cpp"),
            Object(NonMatching, "game/player_water_submerge.cpp"),
            Object(NonMatching, "game/player_water_leap.cpp"),
            Object(NonMatching, "game/player_shore_reach.cpp"),
            Object(NonMatching, "game/player_ground_mode.cpp"),
            Object(NonMatching, "game/player_falling_noise.cpp"),
            Object(NonMatching, "game/player_swim_force.cpp"),
            Object(NonMatching, "game/player_jump_tuning.cpp"),
            Object(NonMatching, "game/player_attack_end.cpp"),
            Object(Matching, "game/CActorAssociates.cpp"),
            Object(Matching, "game/CActorAssociates_destroy.cpp"),
            Object(Matching, "game/CDamageInfo.cpp"),
            Object(Matching, "game/collision_octree_might_touch.cpp"),
            Object(Matching, "game/collision_octree_leaf.cpp"),
            Object(Matching, "game/collision_octree_touches_ray.cpp"),
            Object(Matching, "game/collision_octree_load_faces.cpp"),
            Object(NonMatching, "game/collision_octree_load_face_lists.cpp"),
            Object(NonMatching, "game/collision_octree_load_nodes.cpp"),
            Object(NonMatching, "game/collision_octree_load.cpp"),
            Object(NonMatching, "game/collision_octree_unload.cpp"),
            Object(NonMatching, "game/collision_octree_traverse.cpp"),
            Object(Matching, "game/collision_octree_query.cpp"),
            Object(NonMatching, "game/collision_octree_ray_collision.cpp"),
            Object(NonMatching, "game/collision_octree_sphere_collision.cpp"),
            Object(Matching, "game/collision_octree.cpp"),
            Object(NonMatching, "game/collision_octree_part_info.cpp"),
            Object(NonMatching, "game/collision_part_info_new.cpp"),
            Object(NonMatching, "game/collision_part_ctor.cpp"),
            Object(NonMatching, "game/collision_part_test.cpp"),
            Object(NonMatching, "game/collision_subspace.cpp"),
            Object(NonMatching, "game/cylinder_collision_part.cpp"),
            Object(Matching, "game/safe_ptr.cpp"),
            Object(Matching, "game/safe_ptr_access.cpp"),
            Object(Matching, "game/safe_ptr_destroy.cpp"),
            Object(Matching, "game/safe_ptr_link.cpp"),
            Object(Matching, "game/safe_ptr_copy_assign.cpp"),
            Object(Matching, "game/game_allocator.cpp"),
            Object(NonMatching, "game/level_focus.cpp"),
            Object(NonMatching, "game/level_load.cpp"),
            Object(NonMatching, "game/level_actor_id.cpp"),
            Object(NonMatching, "game/level_just_loaded.cpp"),
            Object(NonMatching, "game/level_resources_loaded.cpp"),
            Object(NonMatching, "game/level_render_list.cpp"),
            Object(NonMatching, "game/level_camera.cpp"),
            Object(NonMatching, "game/level_fragment_init.cpp"),
            Object(NonMatching, "game/level_fragment_render.cpp"),
            Object(NonMatching, "game/level_fragment_update.cpp"),
            Object(NonMatching, "game/level_fragment_actor.cpp"),
            Object(NonMatching, "game/level_fragment_load.cpp"),
            Object(NonMatching, "game/level_fragment_spawn.cpp"),
            Object(NonMatching, "game/level_fragment_clear.cpp"),
            Object(NonMatching, "game/level_fragment_state.cpp"),
            Object(NonMatching, "game/level_fragment_bind.cpp"),
            Object(Matching, "game/actor_list.cpp"),
            Object(Matching, "game/actor_list_init.cpp"),
            Object(Matching, "game/actor_list_clear.cpp"),
            Object(Matching, "game/actor_list_push.cpp"),
            Object(Matching, "game/actor_list_erase.cpp"),
            Object(Matching, "game/safe_ptr_copy.cpp"),

            Object(Matching, "game/actor_list_begin.cpp"),
            Object(Matching, "game/actor_list_const.cpp"),
            Object(Matching, "game/allocator_callbacks.cpp"),
            Object(Matching, "game/allocator_callback_release.cpp"),
            Object(Matching, "game/string_allocate.cpp"),
            Object(Matching, "game/string_release.cpp"),
            Object(Matching, "game/string_allocator.cpp"),
            Object(Matching, "game/x_string.cpp"),
            Object(Matching, "game/x_memory.cpp"),
            Object(Matching, "game/x_memcpy.cpp"),
            Object(Matching, "game/x_string_delete.cpp"),
            Object(Matching, "game/x_string_copy_ctor.cpp"),
            Object(Matching, "game/x_string_cstr_ctor.cpp"),
            Object(Matching, "game/x_string_assign_count.cpp"),
            Object(Matching, "game/x_string_assign_fill.cpp"),
            Object(Matching, "game/x_string_data.cpp"),
            Object(Matching, "game/x_string_clear.cpp"),
            Object(Matching, "game/x_string_mutation.cpp"),
            Object(Matching, "game/x_string_swap.cpp"),
            Object(Matching, "game/x_string_search.cpp"),
            Object(Matching, "game/x_string_lower.cpp"),
            Object(Matching, "game/x_string_resize.cpp"),
            Object(Matching, "game/x_string_reserve.cpp"),
            Object(Matching, "game/x_memcpy_pointer.cpp"),
            Object(Matching, "game/x_character.cpp"),
            Object(Matching, "game/x_strupr.cpp"),
            Object(Matching, "game/x_case.cpp"),

            Object(Matching, "game/x_stricmp.cpp"),
            Object(Matching, "game/x_strnicmp.cpp"),
            Object(Matching, "game/x_random.cpp"),
            Object(Matching, "game/x_frand.cpp"),
            Object(Matching, "game/x_strncpy.cpp"),
            Object(Matching, "game/x_strcat.cpp"),
            Object(Matching, "game/x_strcompare.cpp"),
            Object(Matching, "game/x_strstr.cpp"),
            Object(Matching, "game/allocator_factory.cpp"),
            Object(Matching, "game/allocator_end.cpp"),
            Object(Matching, "game/allocator_access.cpp"),
            Object(Matching, "game/allocator_terminate.cpp"),
            Object(Matching, "game/allocator_context_allocate.cpp"),
            Object(Matching, "game/allocator_context_debug.cpp"),
            Object(Matching, "game/allocator_context_release.cpp"),
            Object(Matching, "game/allocator_flush.cpp"),
            Object(Matching, "game/allocator_ensure.cpp"),
            Object(Matching, "game/allocator_install.cpp"),
            Object(Matching, "game/allocator_debug_print.cpp"),
            Object(Matching, "game/allocator_debug_dispatch.cpp"),
            Object(Matching, "game/bucket_create_page.cpp"),


            Object(Matching, "game/small_block.cpp"),
            Object(Matching, "game/small_block_init.cpp"),
                        Object(NonMatching, "game/minigame_ring_spawn.cpp"),
            Object(NonMatching, "game/minigame_ring_radius.cpp"),
            Object(NonMatching, "game/minigame_ring_active.cpp"),
            Object(NonMatching, "game/minigame_ring_pickup.cpp"),
            Object(NonMatching, "game/minigame_ring_score.cpp"),
            Object(NonMatching, "game/text_iterator_cause.cpp"),
            Object(NonMatching, "game/text_iterator_step.cpp"),
            Object(NonMatching, "game/text_iterator_init.cpp"),
            Object(NonMatching, "game/text_iterator_parse.cpp"),
            Object(NonMatching, "game/text_iterator_token.cpp"),
            Object(NonMatching, "game/text_iterator_setup.cpp"),
            Object(NonMatching, "game/text_iterator_ctor.cpp"),
            Object(NonMatching, "game/text_iterator_advance.cpp"),
            Object(NonMatching, "game/text_iterator_seek.cpp"),
            Object(NonMatching, "game/text_iterator_format.cpp"),
            Object(NonMatching, "game/text_iterator_render.cpp"),
        Object(NonMatching, "game/cgamehud_dt.cpp"),
        Object(NonMatching, "game/cgamehud_initialize.cpp"),
        Object(NonMatching, "game/cgamehud_update.cpp"),
        Object(NonMatching, "game/fn_8015a668.cpp"),
        Object(NonMatching, "game/cgamehud_hideletterboxbars.cpp"),
        Object(NonMatching, "game/fn_8015a730.cpp"),
        Object(NonMatching, "game/fn_8015a7f8.cpp"),
        Object(NonMatching, "game/fn_8015a830.cpp"),
        Object(NonMatching, "game/fn_8015a8f0.cpp"),
        Object(NonMatching, "game/fn_8015a9a0.cpp"),
        Object(NonMatching, "game/fn_8015a9f4.cpp"),
        Object(NonMatching, "game/fn_8015aa14.cpp"),
        Object(NonMatching, "game/fn_8015aa78.cpp"),
        Object(NonMatching, "game/fn_8015ab44.cpp"),
        Object(NonMatching, "game/fn_8015ab70.cpp"),
        Object(NonMatching, "game/fn_8015abe8.cpp"),
        Object(NonMatching, "game/fn_8015ae28.cpp"),
        Object(NonMatching, "game/fn_8015af68.cpp"),
        Object(NonMatching, "game/fn_8015b634.cpp"),
        Object(NonMatching, "game/fn_8015bc3c.cpp"),
        Object(NonMatching, "game/fn_8015be34.cpp"),
        Object(NonMatching, "game/fn_8015c108.cpp"),
        Object(NonMatching, "game/fn_8015c384.cpp"),
        Object(NonMatching, "game/fn_8015c3ac.cpp"),
        Object(NonMatching, "game/fn_8015c440.cpp"),
        Object(NonMatching, "game/fn_8015c4d8.cpp"),
        Object(NonMatching, "game/fn_8015c4f4.cpp"),
        Object(NonMatching, "game/fn_8015c534.cpp"),
        Object(NonMatching, "game/fn_8015c54c.cpp"),
        Object(NonMatching, "game/fn_8015c578.cpp"),
        Object(NonMatching, "game/fn_8015c6a8.cpp"),
        Object(NonMatching, "game/fn_8015c890.cpp"),
        Object(NonMatching, "game/fn_8015cb8c.cpp"),
        Object(NonMatching, "game/fn_8015cd9c.cpp"),
        Object(NonMatching, "game/fn_8015cdc4.cpp"),
        Object(NonMatching, "game/fn_8015cdf4.cpp"),
        Object(NonMatching, "game/fn_8015ce28.cpp"),
        Object(NonMatching, "game/fn_8015ce34.cpp"),
        Object(NonMatching, "game/fn_8015ceb4.cpp"),
        Object(NonMatching, "game/fn_8015cee4.cpp"),
        Object(NonMatching, "game/fn_8015cf0c.cpp"),
        Object(NonMatching, "game/fn_8015cf2c.cpp"),
        Object(NonMatching, "game/fn_8015cfac.cpp"),
        Object(NonMatching, "game/fn_8015cfdc.cpp"),
        Object(NonMatching, "game/fn_8015d004.cpp"),
        Object(NonMatching, "game/fn_8015d024.cpp"),
        Object(NonMatching, "game/fn_8015d0a4.cpp"),
        Object(NonMatching, "game/cheartcounter_valuetoshow.cpp"),
        Object(NonMatching, "game/fn_8015d0fc.cpp"),
        Object(NonMatching, "game/fn_8015d128.cpp"),
        Object(NonMatching, "game/fn_8015d264.cpp"),
        Object(NonMatching, "game/fn_8015d49c.cpp"),
        Object(NonMatching, "game/fn_8015d4c4.cpp"),
        Object(NonMatching, "game/fn_8015d4f4.cpp"),
        Object(NonMatching, "game/fn_8015d568.cpp"),
        Object(NonMatching, "game/fn_8015d5c4.cpp"),
        Object(NonMatching, "game/fn_8015d624.cpp"),
        Object(NonMatching, "game/fn_8015d644.cpp"),
        Object(NonMatching, "game/fn_8015d670.cpp"),
        Object(NonMatching, "game/fn_8015d888.cpp"),
        Object(NonMatching, "game/fn_8015dd20.cpp"),
        Object(NonMatching, "game/fn_8015ddc8.cpp"),
        Object(NonMatching, "game/fn_8015ddf8.cpp"),
        Object(NonMatching, "game/fn_8015dfd4.cpp"),
        Object(NonMatching, "game/fn_8015e43c.cpp"),
        Object(NonMatching, "game/fn_8015e98c.cpp"),
        Object(NonMatching, "game/fn_8015ec44.cpp"),
        Object(NonMatching, "game/fn_8015ec6c.cpp"),
        Object(NonMatching, "game/fn_8015ecd8.cpp"),
        Object(NonMatching, "game/fn_8015edb0.cpp"),
        Object(NonMatching, "game/fn_8015ee2c.cpp"),
        Object(NonMatching, "game/fn_8015ee54.cpp"),
        Object(NonMatching, "game/fn_8015ee80.cpp"),
        Object(NonMatching, "game/fn_8015eeb8.cpp"),
        Object(NonMatching, "game/fn_8015eed8.cpp"),
        Object(NonMatching, "game/fn_8015eef8.cpp"),
        Object(NonMatching, "game/fn_8015ef18.cpp"),
        Object(NonMatching, "game/fn_8015ef48.cpp"),
        Object(NonMatching, "game/fn_8015efa4.cpp"),
        Object(NonMatching, "game/fn_8015f0bc.cpp"),
        Object(NonMatching, "game/fn_8015f238.cpp"),
        Object(NonMatching, "game/fn_8015f254.cpp"),
        Object(NonMatching, "game/fn_8015f284.cpp"),
        Object(NonMatching, "game/fn_8015f2f0.cpp"),
        Object(NonMatching, "game/cgamecause_createcause.cpp"),
        Object(NonMatching, "game/fn_8015f474.cpp"),
        Object(NonMatching, "game/conditionistrue_19chitbycreaturecausecfpc6cactorpc6cactorpcv.cpp"),
        Object(NonMatching, "game/fn_8015f858.cpp"),
        Object(NonMatching, "game/fn_8015f880.cpp"),
        Object(NonMatching, "game/fn_8015f8cc.cpp"),
        Object(NonMatching, "game/fn_8015f928.cpp"),
        Object(NonMatching, "game/fn_8015f974.cpp"),
        Object(NonMatching, "game/fn_8015f9d0.cpp"),
        Object(NonMatching, "game/fn_8015fa18.cpp"),
        Object(NonMatching, "game/fn_8015fa74.cpp"),
        Object(NonMatching, "game/fn_8015fac4.cpp"),
        Object(NonMatching, "game/fn_8015fb00.cpp"),
        Object(NonMatching, "game/fn_8015fb5c.cpp"),
        Object(NonMatching, "game/fn_8015fb74.cpp"),
        Object(NonMatching, "game/fn_8015fbb0.cpp"),
        Object(NonMatching, "game/fn_8015fbd0.cpp"),
        Object(NonMatching, "game/fn_8015fc90.cpp"),
        Object(NonMatching, "game/cgameconditional_createlinkconditional.cpp"),
        Object(NonMatching, "game/fn_8015fd14.cpp"),
        Object(NonMatching, "game/fn_80160020.cpp"),
        Object(NonMatching, "game/fn_80160078.cpp"),
        Object(NonMatching, "game/cgameevent_createlinkevent.cpp"),
        Object(NonMatching, "game/fn_8016043c.cpp"),
        Object(NonMatching, "game/fn_8016062c.cpp"),
        Object(NonMatching, "game/fn_801607fc.cpp"),
        Object(NonMatching, "game/apply_30clinkeventtodisplayjinxmessagecfp6cactorp6cactorp6cactor.cpp"),
        Object(NonMatching, "game/fn_801609dc.cpp"),
        Object(NonMatching, "game/fn_80160b68.cpp"),
        Object(NonMatching, "game/fn_80161050.cpp"),
        Object(NonMatching, "game/cspecialcaselinkevent_determinepausemenuhinttext.cpp"),
        Object(NonMatching, "game/correctworldandheartcounters.cpp"),
        Object(NonMatching, "game/setglobalfingertoselectedheartactor.cpp"),
        Object(NonMatching, "game/fn_80161c30.cpp"),
        Object(NonMatching, "game/fn_80161d70.cpp"),
        Object(NonMatching, "game/fn_80161e88.cpp"),
        Object(NonMatching, "game/fn_80162088.cpp"),
        Object(NonMatching, "game/cvexxcountdownlinkevent_starttimer.cpp"),
        Object(NonMatching, "game/fn_801624f8.cpp"),
        Object(NonMatching, "game/chudlinkevent_apply.cpp"),
        Object(NonMatching, "game/cspawnonlevelreloadlinkevent_apply.cpp"),
        Object(NonMatching, "game/fn_80162cdc.cpp"),
        Object(NonMatching, "game/fn_80162f40.cpp"),
        Object(NonMatching, "game/fn_80162f68.cpp"),
        Object(NonMatching, "game/fn_80162fac.cpp"),
        Object(NonMatching, "game/fn_8016301c.cpp"),
        Object(NonMatching, "game/fn_80163058.cpp"),
        Object(NonMatching, "game/fn_801630b4.cpp"),
        Object(NonMatching, "game/fn_8016312c.cpp"),
        Object(NonMatching, "game/fn_80163174.cpp"),
        Object(NonMatching, "game/fn_801631d0.cpp"),
        Object(NonMatching, "game/fn_8016322c.cpp"),
        Object(NonMatching, "game/fn_80163270.cpp"),
        Object(NonMatching, "game/fn_801632fc.cpp"),
        Object(NonMatching, "game/fn_80163358.cpp"),
        Object(NonMatching, "game/fn_801633b4.cpp"),
        Object(NonMatching, "game/fn_80163410.cpp"),
        Object(NonMatching, "game/fn_80163464.cpp"),
        Object(NonMatching, "game/fn_801634c0.cpp"),
        Object(NonMatching, "game/fn_80163548.cpp"),
        Object(NonMatching, "game/fn_80163644.cpp"),
        Object(NonMatching, "game/fn_8016368c.cpp"),
        Object(NonMatching, "game/fn_80163738.cpp"),
        Object(NonMatching, "game/fn_80163794.cpp"),
        Object(NonMatching, "game/cvexxfeatureslinkevent_apply.cpp"),
        Object(NonMatching, "game/fn_80163888.cpp"),
        Object(NonMatching, "game/fn_801638e4.cpp"),
        Object(NonMatching, "game/fn_80163938.cpp"),
        Object(NonMatching, "game/fn_801639ec.cpp"),
        Object(NonMatching, "game/fn_80163a3c.cpp"),
        Object(NonMatching, "game/fn_80163a98.cpp"),
        Object(NonMatching, "game/fn_80163ad4.cpp"),
        Object(NonMatching, "game/fn_80163b00.cpp"),
        Object(NonMatching, "game/fn_80163b5c.cpp"),
        Object(NonMatching, "game/fn_80163bac.cpp"),
        Object(NonMatching, "game/fn_80163c2c.cpp"),
        Object(NonMatching, "game/fn_80163c68.cpp"),
        Object(NonMatching, "game/fn_80163c90.cpp"),
        Object(NonMatching, "game/fn_80163cec.cpp"),
        Object(NonMatching, "game/fn_80163d34.cpp"),
        Object(NonMatching, "game/fn_80163d90.cpp"),
        Object(NonMatching, "game/fn_80163dcc.cpp"),
        Object(NonMatching, "game/fn_80163e4c.cpp"),
        Object(NonMatching, "game/fn_80163ea8.cpp"),
        Object(NonMatching, "game/fn_80163ed4.cpp"),
        Object(NonMatching, "game/fn_80163efc.cpp"),
        Object(NonMatching, "game/fn_80163f44.cpp"),
        Object(NonMatching, "game/cgamematerial_apply2.cpp"),
        Object(NonMatching, "game/fn_80164024.cpp"),
        Object(NonMatching, "game/fn_80164050.cpp"),
        Object(NonMatching, "game/fn_80164058.cpp"),
        Object(NonMatching, "game/fn_80164074.cpp"),
        Object(NonMatching, "game/fn_801640bc.cpp"),
        Object(NonMatching, "game/fn_801640f8.cpp"),
        Object(NonMatching, "game/fn_80164128.cpp"),
        Object(NonMatching, "game/fn_80164148.cpp"),
        Object(NonMatching, "game/fn_80164168.cpp"),
        Object(NonMatching, "game/fn_8016527c.cpp"),
        Object(NonMatching, "game/fn_80165618.cpp"),
        Object(NonMatching, "game/fn_80165884.cpp"),
        Object(NonMatching, "game/fn_80165fb0.cpp"),
        Object(NonMatching, "game/fn_80166104.cpp"),
        Object(NonMatching, "game/fn_80166250.cpp"),
        Object(NonMatching, "game/fn_8016673c.cpp"),
        Object(NonMatching, "game/fn_801667e0.cpp"),
        Object(NonMatching, "game/fn_80166940.cpp"),
        Object(NonMatching, "game/fn_80166f18.cpp"),
        Object(NonMatching, "game/fn_80166f64.cpp"),
        Object(NonMatching, "game/fn_80166fb8.cpp"),
        Object(NonMatching, "game/fn_80167074.cpp"),
        Object(NonMatching, "game/fn_801670c4.cpp"),
        Object(NonMatching, "game/crecentplayerattacks_clear.cpp"),
        Object(NonMatching, "game/crecentplayerattacks_hasrecentvictim.cpp"),
        Object(NonMatching, "game/crecentplayerattacks_addrecentvictim.cpp"),
        Object(NonMatching, "game/fn_801671cc.cpp"),
        Object(NonMatching, "game/fn_80167288.cpp"),
        Object(NonMatching, "game/fn_80167398.cpp"),
        Object(NonMatching, "game/fn_801673d4.cpp"),
        Object(NonMatching, "game/fn_80167440.cpp"),
        Object(NonMatching, "game/fn_80167468.cpp"),
        Object(NonMatching, "game/cvexxfireballmode_isactive.cpp"),
        Object(NonMatching, "game/fn_80167504.cpp"),
        Object(NonMatching, "game/fn_80167510.cpp"),
        Object(NonMatching, "game/fn_80167614.cpp"),
        Object(NonMatching, "game/fn_80167640.cpp"),
        Object(NonMatching, "game/fn_80167840.cpp"),
        Object(NonMatching, "game/fn_80167990.cpp"),
        Object(NonMatching, "game/setup_13cplayerobjectfv.cpp"),
        Object(NonMatching, "game/fn_8016b124.cpp"),
        Object(NonMatching, "game/fn_8016b604.cpp"),
        Object(NonMatching, "game/fn_8016b6c0.cpp"),
        Object(NonMatching, "game/fn_8016bc9c.cpp"),
        Object(NonMatching, "game/fn_8016be28.cpp"),
        Object(NonMatching, "game/fn_8016bfb4.cpp"),
        Object(NonMatching, "game/fn_8016c218.cpp"),
        Object(NonMatching, "game/fn_8016c50c.cpp"),
        Object(NonMatching, "game/fn_8016c64c.cpp"),
        Object(NonMatching, "game/fn_8016c84c.cpp"),
        Object(NonMatching, "game/fn_8016c970.cpp"),
        Object(NonMatching, "game/fn_8016cabc.cpp"),
        Object(NonMatching, "game/fn_8016cd20.cpp"),
        Object(NonMatching, "game/fn_8016cfd8.cpp"),
        Object(NonMatching, "game/fn_8016d0f8.cpp"),
        Object(NonMatching, "game/fn_8016d41c.cpp"),
        Object(NonMatching, "game/fn_8016d55c.cpp"),
        Object(NonMatching, "game/fn_8016d960.cpp"),
        Object(NonMatching, "game/fn_8016dd68.cpp"),
        Object(NonMatching, "game/fn_8016de90.cpp"),
        Object(NonMatching, "game/fn_8016e194.cpp"),
        Object(NonMatching, "game/fn_8016e2c8.cpp"),
        Object(NonMatching, "game/fn_8016e51c.cpp"),
        Object(NonMatching, "game/fn_8016e6b8.cpp"),
        Object(NonMatching, "game/fn_8016e808.cpp"),
        Object(NonMatching, "game/fn_8016eac8.cpp"),
        Object(NonMatching, "game/fn_8016ec40.cpp"),
        Object(NonMatching, "game/fn_8016ee08.cpp"),
        Object(NonMatching, "game/fn_8016ef28.cpp"),
        Object(NonMatching, "game/fn_8016f20c.cpp"),
        Object(NonMatching, "game/fn_8016f340.cpp"),
        Object(NonMatching, "game/fn_8016f5fc.cpp"),
        Object(NonMatching, "game/fn_8016f868.cpp"),
        Object(NonMatching, "game/fn_8016fcc4.cpp"),
        Object(NonMatching, "game/fn_8017019c.cpp"),
        Object(NonMatching, "game/fn_80170358.cpp"),
        Object(NonMatching, "game/fn_801704b4.cpp"),
        Object(NonMatching, "game/fn_80170598.cpp"),
        Object(NonMatching, "game/fn_801706d0.cpp"),
        Object(NonMatching, "game/fn_80170988.cpp"),
        Object(NonMatching, "game/fn_80170d80.cpp"),
        Object(NonMatching, "game/fn_801710f0.cpp"),
        Object(NonMatching, "game/fn_8017124c.cpp"),
        Object(NonMatching, "game/fn_801715cc.cpp"),
        Object(NonMatching, "game/fn_801716a4.cpp"),
        Object(NonMatching, "game/fn_80171858.cpp"),
        Object(NonMatching, "game/fn_801719e0.cpp"),
        Object(NonMatching, "game/fn_80171bec.cpp"),
        Object(NonMatching, "game/fn_80171cb0.cpp"),
        Object(NonMatching, "game/fn_80172058.cpp"),
        Object(NonMatching, "game/fn_80172190.cpp"),
        Object(NonMatching, "game/fn_801722f0.cpp"),
        Object(NonMatching, "game/fn_801723ec.cpp"),
        Object(NonMatching, "game/fn_8017283c.cpp"),
        Object(NonMatching, "game/fn_80172944.cpp"),
        Object(NonMatching, "game/fn_80172b90.cpp"),
        Object(NonMatching, "game/fn_80172ca8.cpp"),
        Object(NonMatching, "game/fn_80172d98.cpp"),
        Object(NonMatching, "game/fn_80172ed8.cpp"),
        Object(NonMatching, "game/fn_8017306c.cpp"),
        Object(NonMatching, "game/fn_80173190.cpp"),
        Object(NonMatching, "game/fn_801733d8.cpp"),
        Object(NonMatching, "game/fn_80173618.cpp"),
        Object(NonMatching, "game/fn_8017383c.cpp"),
        Object(NonMatching, "game/fn_80173f94.cpp"),
        Object(NonMatching, "game/fn_8017416c.cpp"),
        Object(NonMatching, "game/fn_801744cc.cpp"),
        Object(NonMatching, "game/fn_801746a0.cpp"),
        Object(NonMatching, "game/fn_80174920.cpp"),
        Object(NonMatching, "game/cplayerobject_orientplayeroncliff.cpp"),
        Object(NonMatching, "game/fn_80174ca4.cpp"),
        Object(NonMatching, "game/fn_801752f4.cpp"),
        Object(NonMatching, "game/fn_80175520.cpp"),
        Object(NonMatching, "game/fn_80175754.cpp"),
        Object(NonMatching, "game/cplayerobject_moveactivehandclimbing.cpp"),
        Object(NonMatching, "game/fn_80175a7c.cpp"),
        Object(NonMatching, "game/fn_80175bfc.cpp"),
        Object(NonMatching, "game/fn_80176224.cpp"),
        Object(NonMatching, "game/fn_80176394.cpp"),
        Object(NonMatching, "game/fn_801766c0.cpp"),
        Object(NonMatching, "game/fn_80176ff4.cpp"),
        Object(NonMatching, "game/fn_80177104.cpp"),
        Object(NonMatching, "game/fn_8017722c.cpp"),
        Object(NonMatching, "game/fn_8017738c.cpp"),
        Object(NonMatching, "game/fn_80177690.cpp"),
        Object(NonMatching, "game/fn_801777d0.cpp"),
        Object(NonMatching, "game/fn_80179684.cpp"),
        Object(NonMatching, "game/fn_80179810.cpp"),
        Object(NonMatching, "game/fn_80179970.cpp"),
        Object(NonMatching, "game/fn_80179a58.cpp"),
        Object(NonMatching, "game/fn_80179ca8.cpp"),
        Object(NonMatching, "game/fn_8017a108.cpp"),
        Object(NonMatching, "game/fn_8017a2ec.cpp"),
        Object(NonMatching, "game/fn_8017a3e4.cpp"),
        Object(NonMatching, "game/fn_8017a524.cpp"),
        Object(NonMatching, "game/fn_8017a784.cpp"),
        Object(NonMatching, "game/fn_8017a820.cpp"),
        Object(NonMatching, "game/fn_8017a918.cpp"),
        Object(NonMatching, "game/fn_8017ac60.cpp"),
        Object(NonMatching, "game/fn_8017ad40.cpp"),
        Object(NonMatching, "game/checkforgroundjustbelowfeet_13cplayerobjectfr10ccollision.cpp"),
        Object(NonMatching, "game/wallinfrontofplayer_13cplayerobjectcfrc10ccollision.cpp"),
        Object(NonMatching, "game/handlefootspherecollision_13cplayerobjectfrc10ccollisionf.cpp"),
        Object(NonMatching, "game/calculateredirectedstepparalleltowall_13cplayerobjectcfrc10ccollisionf.cpp"),
        Object(NonMatching, "game/fn_8017c5cc.cpp"),
        Object(NonMatching, "game/fn_8017c76c.cpp"),
        Object(NonMatching, "game/fn_8017c96c.cpp"),
        Object(NonMatching, "game/fn_8017cc58.cpp"),
        Object(NonMatching, "game/fn_8017d100.cpp"),
        Object(NonMatching, "game/fn_8017d548.cpp"),
        Object(NonMatching, "game/fn_8017d67c.cpp"),
        Object(NonMatching, "game/fn_8017d990.cpp"),
        Object(NonMatching, "game/fn_8017da74.cpp"),
        Object(NonMatching, "game/fn_8017dfc0.cpp"),
        Object(NonMatching, "game/fn_8017e100.cpp"),
        Object(NonMatching, "game/fn_8017e210.cpp"),
        Object(NonMatching, "game/fn_8017e384.cpp"),
        Object(NonMatching, "game/fn_8017e50c.cpp"),
        Object(NonMatching, "game/fn_8017e6e0.cpp"),
        Object(NonMatching, "game/fn_8017e854.cpp"),
        Object(NonMatching, "game/fn_8017e934.cpp"),
        Object(NonMatching, "game/fn_8017ed88.cpp"),
        Object(NonMatching, "game/fn_8017f180.cpp"),
        Object(NonMatching, "game/fn_8017f34c.cpp"),
        Object(NonMatching, "game/fn_8017f78c.cpp"),
        Object(NonMatching, "game/fn_8017f8d8.cpp"),
        Object(NonMatching, "game/fn_8017fa6c.cpp"),
        Object(NonMatching, "game/fn_8017fd6c.cpp"),
        Object(NonMatching, "game/fn_8017fe1c.cpp"),
        Object(NonMatching, "game/fn_8017ff0c.cpp"),
        Object(NonMatching, "game/fn_80188da8.cpp"),
        Object(NonMatching, "game/fn_80188ee4.cpp"),
        Object(NonMatching, "game/fn_80189048.cpp"),
        Object(NonMatching, "game/fn_80189190.cpp"),
        Object(NonMatching, "game/fn_801892ec.cpp"),
        Object(NonMatching, "game/fn_801895c8.cpp"),
        Object(NonMatching, "game/fn_80189668.cpp"),
        Object(NonMatching, "game/fn_80189790.cpp"),
        Object(NonMatching, "game/fn_8018988c.cpp"),
        Object(NonMatching, "game/fn_80189be4.cpp"),
        Object(NonMatching, "game/fn_80189d38.cpp"),
        Object(NonMatching, "game/fn_8018a288.cpp"),
        Object(NonMatching, "game/fn_8018a40c.cpp"),
        Object(NonMatching, "game/fn_8018afb4.cpp"),
        Object(NonMatching, "game/fn_8018b1a8.cpp"),
        Object(NonMatching, "game/fn_8018c828.cpp"),
        Object(NonMatching, "game/fn_8018ca1c.cpp"),
        Object(NonMatching, "game/fn_8018d5ec.cpp"),
        Object(NonMatching, "game/fn_8018eea0.cpp"),
        Object(NonMatching, "game/fn_8018f064.cpp"),
        Object(NonMatching, "game/fn_8018f14c.cpp"),
        Object(NonMatching, "game/fn_8018f2d0.cpp"),
        Object(NonMatching, "game/fn_8018f564.cpp"),
        Object(NonMatching, "game/fn_8018f658.cpp"),
        Object(NonMatching, "game/fn_8018f87c.cpp"),
        Object(NonMatching, "game/fn_80193190.cpp"),
        Object(NonMatching, "game/fn_8019319c.cpp"),
        Object(NonMatching, "game/fn_801931e4.cpp"),
        Object(NonMatching, "game/fn_801931f0.cpp"),
        Object(NonMatching, "game/fn_801931fc.cpp"),
        Object(NonMatching, "game/fn_80193270.cpp"),
        Object(NonMatching, "game/fn_801932a4.cpp"),
        Object(NonMatching, "game/fn_8019331c.cpp"),
        Object(NonMatching, "game/fn_801933f0.cpp"),
        Object(NonMatching, "game/initializeinventory_13cplayerobjectfv.cpp"),
        Object(NonMatching, "game/fn_80193490.cpp"),
        Object(NonMatching, "game/fn_801934fc.cpp"),
        Object(NonMatching, "game/fn_801935f4.cpp"),
        Object(NonMatching, "game/fn_80193624.cpp"),
        Object(NonMatching, "game/fn_801936b4.cpp"),
        Object(NonMatching, "game/fn_801936f4.cpp"),
        Object(NonMatching, "game/fn_80193748.cpp"),
        Object(NonMatching, "game/fn_801937d8.cpp"),
        Object(NonMatching, "game/fn_8019381c.cpp"),
        Object(NonMatching, "game/fn_8019384c.cpp"),
        Object(NonMatching, "game/fn_8019387c.cpp"),
        Object(NonMatching, "game/fn_801938ac.cpp"),
        Object(NonMatching, "game/fn_801938dc.cpp"),
        Object(NonMatching, "game/fn_8019390c.cpp"),
        Object(NonMatching, "game/fn_8019393c.cpp"),
        Object(NonMatching, "game/fn_801939a0.cpp"),
        Object(NonMatching, "game/fn_801939d0.cpp"),
        Object(NonMatching, "game/fn_80193a00.cpp"),
        Object(NonMatching, "game/fn_80193a30.cpp"),
        Object(NonMatching, "game/fn_80193a60.cpp"),
        Object(NonMatching, "game/fn_80193aa4.cpp"),
        Object(NonMatching, "game/fn_80193ad4.cpp"),
        Object(NonMatching, "game/fn_80193b74.cpp"),
        Object(NonMatching, "game/fn_80193bac.cpp"),
        Object(NonMatching, "game/fn_80193be4.cpp"),
        Object(NonMatching, "game/fn_80193c14.cpp"),
        Object(NonMatching, "game/fn_80193c78.cpp"),
        Object(NonMatching, "game/fn_80193cc4.cpp"),
        Object(NonMatching, "game/fn_80193f24.cpp"),
        Object(NonMatching, "game/fn_80193f28.cpp"),
        Object(NonMatching, "game/fn_80193fe0.cpp"),
        Object(NonMatching, "game/fn_80193fe4.cpp"),
        Object(NonMatching, "game/fn_80193fe8.cpp"),
        Object(NonMatching, "game/fn_80194028.cpp"),
        Object(NonMatching, "game/fn_80194060.cpp"),
        Object(NonMatching, "game/fn_80194080.cpp"),
        Object(NonMatching, "game/fn_801940c4.cpp"),
        Object(NonMatching, "game/fn_80194140.cpp"),
        Object(NonMatching, "game/fn_80194194.cpp"),
        Object(NonMatching, "game/fn_801941dc.cpp"),
        Object(NonMatching, "game/fn_80194224.cpp"),
        Object(NonMatching, "game/fn_80194268.cpp"),
        Object(NonMatching, "game/fn_80194318.cpp"),
        Object(NonMatching, "game/fn_80194348.cpp"),
        Object(NonMatching, "game/fn_8019438c.cpp"),
        Object(NonMatching, "game/fn_801943bc.cpp"),
        Object(NonMatching, "game/fn_801943e0.cpp"),
        Object(NonMatching, "game/fn_80194424.cpp"),
        Object(NonMatching, "game/fn_801944ec.cpp"),
        Object(NonMatching, "game/fn_801944f0.cpp"),
        Object(NonMatching, "game/fn_80194550.cpp"),
        Object(NonMatching, "game/fn_801945b8.cpp"),
        Object(NonMatching, "game/fn_80194618.cpp"),
        Object(NonMatching, "game/fn_80194664.cpp"),
        Object(NonMatching, "game/fn_80194668.cpp"),
        Object(NonMatching, "game/fn_801946d4.cpp"),
        Object(NonMatching, "game/fn_801946d8.cpp"),
        Object(NonMatching, "game/fn_80194758.cpp"),
        Object(NonMatching, "game/fn_8019479c.cpp"),
        Object(NonMatching, "game/fn_8019484c.cpp"),
        Object(NonMatching, "game/fn_80194850.cpp"),
        Object(NonMatching, "game/cplayerobject_waterleaptoshoreadvance.cpp"),
        Object(NonMatching, "game/fn_80194884.cpp"),
        Object(NonMatching, "game/fn_80194938.cpp"),
        Object(NonMatching, "game/fn_8019499c.cpp"),
        Object(NonMatching, "game/fn_80194a64.cpp"),
        Object(NonMatching, "game/fn_80194aec.cpp"),
        Object(NonMatching, "game/fn_80194af0.cpp"),
        Object(NonMatching, "game/fn_80194b74.cpp"),
        Object(NonMatching, "game/fn_80194b78.cpp"),
        Object(NonMatching, "game/fn_80194c2c.cpp"),
        Object(NonMatching, "game/fn_80194c30.cpp"),
        Object(NonMatching, "game/fn_80194c80.cpp"),
        Object(NonMatching, "game/fn_80194ca0.cpp"),
        Object(NonMatching, "game/fn_80194d38.cpp"),
        Object(NonMatching, "game/fn_80194d3c.cpp"),
        Object(NonMatching, "game/fn_80194d88.cpp"),
        Object(NonMatching, "game/fn_80194d8c.cpp"),
        Object(NonMatching, "game/fn_80194dd4.cpp"),
        Object(NonMatching, "game/fn_80194dd8.cpp"),
        Object(NonMatching, "game/fn_80194e90.cpp"),
        Object(NonMatching, "game/fn_80194eb0.cpp"),
        Object(NonMatching, "game/fn_80194eb4.cpp"),
        Object(NonMatching, "game/fn_80194efc.cpp"),
        Object(NonMatching, "game/fn_80194f00.cpp"),
        Object(NonMatching, "game/fn_80194f38.cpp"),
        Object(NonMatching, "game/fn_8019501c.cpp"),
            Object(Matching, "game/bucket_page.cpp"),
            Object(Matching, "game/bucket_core.cpp"),
            Object(Matching, "game/bucket_available.cpp"),
            Object(Matching, "game/bucket_reset.cpp"),
            Object(Matching, "game/bucket_pool.cpp"),

        ],
    },
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("sdk", "SDK Code"),
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
    try:
        from tools.generate_dashboard import generate_dashboard
        generate_dashboard()
    except Exception:
        pass
else:
    sys.exit("Unknown mode: " + args.mode)
