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
    # The fixup-aware wrapper is tracked at tools/wibo.  build/tools/wibo is
    # owned by Ninja's download_tool rule and must remain the upstream binary.
    local_wrapper = Path(__file__).resolve().parent / "tools" / "wibo"
    config.wrapper = local_wrapper if local_wrapper.exists() else args.wrapper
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

# The Dolphin SDK objects in retail were built by CodeWarrior, not ProDG.
# Use these for SDK units only.
sdk_toolchain = "GC/1.2.5n"
# The matrix library schedules `mtlr r0` between the register loads of an epilogue, which 1.2.5n
# does not do (approved for sdk_mtx on 2026-12-22, see AGENTS.md). sdk_thp_dec is approved too, on
# the same day, because of the `mtlr r0` between the register loads of fn_80219C8C.
sdk_mtx_toolchain = "GC/1.2.5"
cflags_sdk = [
    "-nodefaults",
    "-proc gekko",
    "-fp hard",
    "-O4,p",
    "-enum int",
    "-char signed",
    "-inline auto",
    "-Cpp_exceptions off",
    "-RTTI off",
    "-bool off",  # the retail files are C: comparisons yield int
    "-nosyspath",
    "-i src",
]


# SN Systems' prebuilt libm and libgcc came from a compiler that is not in any ProDG release we have.
# tools/sn_library_cc builds it from SN's source. Use these for the SN library units only (approved
# on 2026-12-22, see AGENTS.md).
library_toolchain = "ProDG/3.9.3-library"
cflags_libm = [
    *cflags_base,
    "-lang=c",
    "-O2",
    "-G1024",
    "-msafe-sda",
    "-fno-builtin",
    "-mstrict-align",
]
cflags_libgcc = [
    *cflags_base,
    "-lang=c",
    "-O2",
    "-G1024",
]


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
            Object(Matching, "game/x_stdio.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/x_time.cpp"),
            Object(Matching, "game/x_std_strings.cpp"),
            Object(Matching, "game/audio_api.cpp"),
            Object(Matching, "game/x_qsort.cpp"),
            Object(Matching, "game/x_number.cpp"),
            Object(Matching, "game/x_sscanf.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/container_vector_copies.cpp"),
            Object(Matching, "game/bucket_destroy.cpp"),
            Object(Matching, "game/bucket_stats.cpp"),
            Object(Matching, "game/bucket_report.cpp"),
            Object(Matching, "game/sn_console_write.cpp", extra_cflags=["-G8"]),
            Object(Matching, "game/sn_debugger_stub.cpp"),
            Object(Matching, "game/sn_heap_grow.cpp", extra_cflags=["-G8"]),
            Object(Matching, "game/sn_runtime_helpers.cpp"),
            Object(Matching, "game/sn_va_arg.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/GC_Engine.cpp", extra_cflags=["-mps-float", "-finline-functions", "-DMATCHING_BUILD"]),
            Object(Matching, "game/GC_Font.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/GC_Input.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/GC_MemoryCard.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/GC_MemoryUnit.cpp"),
            Object(Matching, "game/VRAM_GetRenderTargetSuggestedHeight.cpp"),
            Object(Matching, "game/SetZLimits.cpp"),
            # Retail view TUs reserve paired-single FPR stack space with -mps-float.
            Object(Matching, "game/view.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/view_accessors.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/view_core.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/view_convert_point.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/view_math_suite.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/view_orientation_matrices.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/view_planes_and_rays.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/view_screen_ray_and_edges.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/view_box_tests.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/view_bbox_in_view.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/view_horizontal_look.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/view_cleanup.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/fullscreen_effects.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/engine_states.cpp"),
            Object(Matching, "game/snapshot_effect.cpp"),
            Object(Matching, "game/fn_80014ad0.cpp"),
            Object(Matching, "game/x_string_assign.cpp"),
            Object(Matching, "game/x_string_ctors.cpp"),
            Object(Matching, "game/x_string_resize_raw.cpp"),
            Object(Matching, "game/x_strings.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_ax.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_ax_alloc.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_ax_aux.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_ax_command.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_ax_output.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_ax_studio.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_ax_voice.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_ax_profile.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_ppc.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/platform_dvd_memory_bridge.cpp"),
            Object(Matching, "game/platform_gc_dvd_subsystem_suite.cpp"),
            Object(Matching, "game/GC_Video.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/GC_VRAM.cpp"),
            Object(Matching, "game/VRAM_GetRenderTargetSuggestedWidth.cpp"),
            Object(Matching, "game/VRAM_UnRegisterRenderTarget.cpp"),
            Object(Matching, "game/accum_timer.cpp"),
            Object(Matching, "game/INPUTQ.cpp"),
            Object(Matching, "game/smem.cpp"),
            Object(Matching, "game/text_console.cpp"),
            Object(Matching, "game/AudioInstance.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/morph_resource_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/resource_cache_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/texture_resource_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/string_group.cpp"),
            Object(Matching, "game/calculator.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/bit_array.cpp"),
            Object(Matching, "game/text_file.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/debug_channels.cpp"),
            Object(Matching, "game/font.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/general_clock.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/iff.cpp"),
            Object(Matching, "game/intersection.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/schizo_rotation.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/PlainTextFileParser.cpp"),
            Object(Matching, "game/trajectory.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_collision_response.cpp", extra_cflags=["-mps-float"]),
            Object(NonMatching, "game/actor_hierarchy_behavior_suite.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_grid_and_links.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_component_access.cpp"),
            Object(Matching, "game/actor_geometry_resources.cpp"),
            Object(Matching, "game/actor_children.cpp"),
            Object(Matching, "game/actor_transforms.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_activation_collision.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_update_callbacks.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_world_motion.cpp"),
            Object(Matching, "game/actor_collision_queries.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_collision_dispatch.cpp"),
            Object(Matching, "game/actor_lifecycle.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_health_events.cpp"),
            Object(Matching, "game/actor_interactions.cpp"),
            Object(Matching, "game/actor_modes.cpp"),
            Object(Matching, "game/actor_carriers.cpp"),
            Object(Matching, "game/actor_channels.cpp"),
            Object(Matching, "game/actor_spawn.cpp"),
            Object(Matching, "game/actor_direction.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_transitions.cpp"),
            Object(Matching, "game/actor_particle_following.cpp"),
            Object(Matching, "game/actor_link_state.cpp"),
            Object(Matching, "game/actor_collision_placement.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_physics_tumbling.cpp"),
            Object(Matching, "game/actor_physics.cpp"),
            Object(Matching, "game/actor_associates.cpp"),
            Object(Matching, "game/actor_specialties.cpp"),
            Object(Matching, "game/actor_physics_floating.cpp"),
            Object(Matching, "game/actor_draw_info.cpp"),
            Object(Matching, "game/actor_health_info.cpp"),
            Object(Matching, "game/actor_alpha.cpp"),
            Object(Matching, "game/actor_set_alpha.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_gravity.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_damaged.cpp"),
            Object(Matching, "game/actor_tracking.cpp"),
            Object(Matching, "game/actor_draw_dist.cpp"),
            Object(Matching, "game/actor_max_draw_dist.cpp"),
            Object(Matching, "game/actor_type_info.cpp"),
            Object(Matching, "game/actor_class_name.cpp"),
            Object(Matching, "game/actor_creation_lookup.cpp"),
            Object(Matching, "game/ActorGrid.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/joystick_info.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_mode.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_type_data.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_type_list.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/camera.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/deity.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/light_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/lightning.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/microphone.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/particle_glue.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/pickup.cpp", extra_cflags=["-mps-float"]),
            Object(NonMatching, "game/portal.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/prop.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/region.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/render_grids.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/render_optimizer.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/screen_flash.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/screen_shake.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/spring_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/spring_system.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/text_message.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/video_actor.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/water_actor.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/widget.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/alpha_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/skeleton.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/skeleton_stream.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/anim_timer.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/anim_geometry.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Mesh.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/morph_targets.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/morph_stream.cpp"),
            Object(Matching, "game/morph_decode.cpp"),
            Object(Matching, "game/morph_evaluate.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/animation_frame_blocks.cpp"),
            Object(Matching, "game/splitting_planes.cpp"),
            # Both update methods reserve eight extra bytes per saved FPR.
            Object(Matching, "game/actor_time_events.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/UncompressedAnimation.cpp"),
                                    Object(Matching, "game/hud_glyph_render.cpp"),
            Object(Matching, "game/VexxDeity.cpp"),
            Object(Matching, "game/AstaniTranslatingText.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/GameHUD.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_channel_connections.cpp"),
            Object(Matching, "game/actor_draw_info_part.cpp"),
            Object(Matching, "game/actor_health.cpp"),
            Object(Matching, "game/actor_key_sequence.cpp"),
            Object(Matching, "game/actor_motion.cpp"),
            Object(Matching, "game/actor_shadow.cpp"),
            Object(Matching, "game/actor_specialties_part.cpp"),
            Object(Matching, "game/actor_timers.cpp"),
            Object(Matching, "game/actor_update_info.cpp"),
            Object(Matching, "game/auto_spin.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/behaviour.cpp"),
            Object(Matching, "game/behaviours.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/bounce_behaviour.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/channel_change_behaviour.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/counters.cpp"),
            Object(Matching, "game/damage_behaviour.cpp"),
            Object(Matching, "game/ground_stepper.cpp"),
            Object(Matching, "game/interest.cpp"),
            Object(Matching, "game/inventory.cpp"),
            Object(Matching, "game/machine_connection.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/move_behaviour.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/path_followers.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/platform_behaviour.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/turn_behaviour.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/blended_camera.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/camera_behavior.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/follow_camera_parameters.cpp"),
            Object(Matching, "game/CameraParms.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/player_action_value.cpp"),
            Object(Matching, "game/CActorAssociates.cpp"),
            Object(Matching, "game/CActorAssociates_destroy.cpp"),
            Object(Matching, "game/collision_cylinder_damage_bridge.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/CDamageInfo.cpp"),
            Object(Matching, "game/camera_behavior_circle.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/camera_behavior_path.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/camera_behavior_point_attract.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/third_person_camera.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/camera_behavior_vector.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/collision.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/CollisionGeometry.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/collision_octree_records.cpp"),
            Object(Matching, "game/collision_octree_might_touch.cpp"),
            Object(Matching, "game/collision_octree_leaf.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/collision_octree_touches_ray.cpp"),
            Object(Matching, "game/collision_octree_load_faces.cpp"),
            Object(Matching, "game/collision_octree_load_face_lists.cpp"),
            Object(Matching, "game/collision_octree_load_nodes.cpp"),
            Object(Matching, "game/collision_octree_load.cpp"),
            Object(Matching, "game/collision_octree_unload.cpp"),
            Object(Matching, "game/collision_octree_traverse.cpp"),
            Object(Matching, "game/collision_octree_query.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/collision_octree_ray_collision.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/collision_octree_sphere_collision.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/collision_octree.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/CollisionPart.cpp"),
            Object(Matching, "game/collision_subspace.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/cylinder_collision_part.cpp"),
            Object(Matching, "game/safe_ptr.cpp"),
            Object(Matching, "game/safe_ptr_access.cpp"),
            Object(Matching, "game/safe_ptr_destroy.cpp"),
            Object(Matching, "game/safe_ptr_link.cpp"),
            Object(Matching, "game/safe_ptr_copy_assign.cpp"),
            Object(Matching, "game/sdk_card_bios.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_card_block.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_card_dir.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_card_check.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_card_mount.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_card_format.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_card_open.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_card_create.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_card_read.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_card_write.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_card_delete.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_card_stat.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_card_net.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_card_unlock.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_card_rdwr.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_db.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_dsp.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_dsp_debug.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_dsp_task.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_dvd_fs.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_dvd.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_dvd_queue.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_dvd_error.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_dvd_fst_load.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_dvd_low.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_exi.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_uart.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_gx_init.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_gx_fifo.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_gx_attr.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_gx_misc.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_gx_geometry.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_gx_framebuffer.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_gx_light.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_gx_texture.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_gx_bump.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_gx_tev.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_gx_pixel.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_gx_transform.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_gx_perf.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_mtx.cpp", toolchain_version=sdk_mtx_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_mtx44.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_alarm.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_alloc.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_arena.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_audio.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_cache.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_context.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_error.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_font.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_interrupt.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_link.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_memory.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_reset.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_reset_switch.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_rtc.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_sync.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_thread.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_time.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_exit.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_mutex.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_os_reboot.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_pad.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_si.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_si_sampling_rate.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_vi.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/crt_format.cpp"),
            Object(Matching, "game/libm_fmod.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_log10.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_floor.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_cosf.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_sinf.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_tanf.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_log.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_kernel_cosf.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_kernel_sinf.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_kernel_tanf.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_rem_pio2f.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_fabsf.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_kernel_rem_pio2f.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_floorf.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_scalbnf.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_copysignf.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libgcc_main.c", toolchain_version=library_toolchain, cflags=cflags_libgcc),
            Object(Matching, "game/libgcc_ashldi3.c", toolchain_version=library_toolchain, cflags=cflags_libgcc),
            Object(Matching, "game/libgcc_ashrdi3.c", toolchain_version=library_toolchain, cflags=cflags_libgcc),
            Object(Matching, "game/libgcc_divdi3.c", toolchain_version=library_toolchain, cflags=cflags_libgcc),
            Object(Matching, "game/libgcc_floatdidf.c", toolchain_version=library_toolchain, cflags=cflags_libgcc),
            Object(Matching, "game/libgcc_lshrdi3.c", toolchain_version=library_toolchain, cflags=cflags_libgcc),
            Object(Matching, "game/libgcc_moddi3.c", toolchain_version=library_toolchain, cflags=cflags_libgcc),
            Object(Matching, "game/libgcc_udivdi3.c", toolchain_version=library_toolchain, cflags=cflags_libgcc),
            Object(Matching, "game/libgcc_umoddi3.c", toolchain_version=library_toolchain, cflags=cflags_libgcc),
            Object(Matching, "game/splash_screen.cpp"),
            Object(Matching, "game/game_main_loop.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/game_allocator.cpp"),
            Object(Matching, "game/game_controllers_front.cpp"),
            Object(Matching, "game/game_controllers.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/save_files_front.cpp"),
            Object(Matching, "game/history.cpp", extra_cflags=["-mps-float"]),
            Object(NonMatching, "game/scene_level_management_suite.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/level_tail.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/level_fragments_suite.cpp"),
            Object(Matching, "game/level_fragments.cpp", extra_cflags=["-mps-float"]),
            Object(NonMatching, "game/particle_container.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/pre_cache_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/link.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/link_cause.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/link_conditional.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/link_event.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/link_event_names.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/post_effect_link_events.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/PredefinedLinkCauses.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/predefined_link_conditionals.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/link_events_front.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/scene_particles_link_events_suite.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/link_events_tail.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/link_events_part2.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/ambient_volume_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/material.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/material_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/nav_data.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/nav_link.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/nav_node.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/path.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/path_node.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/performance_group.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/basic_physics.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/motion_blur_fullscreen_effect.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/post_effects.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/post_processing.cpp", extra_cflags=["-mps-float"]),
            Object(NonMatching, "game/scene_post_processing_sounds_suite.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/sounds_tail.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/text_group.cpp"),
            Object(Matching, "game/visibility.cpp"),
            Object(Matching, "game/actor_8008417c.cpp"),
            Object(Matching, "game/streaming_video_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/material_params_8008459c.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/memory_unit_manager.cpp"),
            Object(Matching, "game/input_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/effect_sys.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/emit_spawn_update.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/emit_emit_step.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/emit_spawn_particle.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/emit_shape_positions.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/emit_shape_pyramid.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/emit_shape_prism_box.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/emit_shape_box_sphere.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/emit_shape_tri.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/load_particle.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/part_def.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/particle.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD"]),
            Object(Matching, "game/particle_formula.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/particle_system.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/particle_system_memory.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/render_particle_table.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/swoosh_definition.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/swoosh.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/animation_resource_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/geometry_resource_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/memory_hierarchy.cpp"),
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
            Object(Matching, "game/audio_spu_memory.cpp"),
            Object(Matching, "game/audio_item_instance_pairs.cpp"),
            Object(Matching, "game/audio_item_object.cpp"),
            Object(Matching, "game/audio_driver.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/audio_platform.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/audio_sample_manager.cpp"),
            Object(Matching, "game/sdk_ai.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_ar.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_arq.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_axfx_reverb.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_axfx.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_mix.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/crt_malloc.cpp"),
            Object(Matching, "game/libm_powf.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_sqrtf.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/crt_exception.c"),
            Object(Matching, "game/jinxed_game.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/jinxed_level.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/level_entry_tasks.cpp"),
            Object(Matching, "game/mascot_saved_game.cpp"),
            Object(Matching, "game/jinxed_world_actor.cpp"),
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
            Object(Matching, "game/debug_stat_counters.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/game_language_settings.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/engine_static_init_80124038.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/vertex_format_setup.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/text_fonts.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/debug_line_segments.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/fog.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_instance_values.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/tree_file.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_tree.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/hot_points.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Materials.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/performance.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/tumbling_physics.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/floating_physics.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/effect.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/particle_emitter_base.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/emit_simple.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/particle_stat_buffer.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/spawn_particle_params.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/defragging_memory_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/aux_defragging_memory_manager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/aux_memory_test.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/compiled_text_part.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/text_file_properties.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/text_value_parsing.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/render_counter.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/sphere_zero.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/named_item_search_tree.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/screen_sprite.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/random_pick_anim_link.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/box_collision_part.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/x_bitmap.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/x_init.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/x_math.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/x_memory_heap.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/allocator_debug_dispatch.cpp"),
            Object(Matching, "game/bucket_create_page.cpp"),


            Object(Matching, "game/small_block.cpp"),
            Object(Matching, "game/small_block_init.cpp"),
            Object(Matching, "game/TextIterator.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/text_iterator_advance.cpp"),
            Object(Matching, "game/text_iterator_seek.cpp"),
            Object(Matching, "game/text_iterator_format.cpp"),
            Object(Matching, "game/text_iterator_render.cpp"),
        Object(Matching, "game/HealthMeter.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/InventoryCounters.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/LetterBoxBars.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/LoadingScreen.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/PowerBar.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/ScreenSlash.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/AccentLight.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/cgamecause_createcause.cpp"),
        Object(Matching, "game/GameCauses.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/cgameconditional_createlinkconditional.cpp"),
        Object(Matching, "game/GameConditionals.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/cgameevent_createlinkevent.cpp"),
        Object(Matching, "game/fn_8016043c.cpp"),
        Object(Matching, "game/fn_8016062c.cpp"),
        Object(Matching, "game/fn_801607fc.cpp"),
        Object(Matching, "game/apply_30clinkeventtodisplayjinxmessagecfp6cactorp6cactorp6cactor.cpp"),
        Object(Matching, "game/fn_801609dc.cpp"),
        Object(Matching, "game/fn_80160b68.cpp"),
        Object(Matching, "game/fn_80161050.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/cspecialcaselinkevent_determinepausemenuhinttext.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/correctworldandheartcounters.cpp"),
        Object(Matching, "game/setglobalfingertoselectedheartactor.cpp"),
        Object(Matching, "game/fn_80161c30.cpp"),
        Object(Matching, "game/fn_80161d70.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_80161e88.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_80162088.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/cvexxcountdownlinkevent_starttimer.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_801624f8.cpp"),
        Object(Matching, "game/chudlinkevent_apply.cpp"),
        Object(Matching, "game/cspawnonlevelreloadlinkevent_apply.cpp"),
        Object(Matching, "game/fn_80162cdc.cpp"),
        Object(Matching, "game/fn_80162f40.cpp"),
        Object(Matching, "game/fn_80162f68.cpp"),
        Object(Matching, "game/fn_80162fac.cpp"),
        Object(Matching, "game/fn_8016301c.cpp"),
        Object(Matching, "game/fn_80163058.cpp"),
        Object(Matching, "game/fn_801630b4.cpp"),
        Object(Matching, "game/fn_8016312c.cpp"),
        Object(Matching, "game/fn_80163174.cpp"),
        Object(Matching, "game/fn_801631d0.cpp"),
        Object(Matching, "game/fn_8016322c.cpp"),
        Object(Matching, "game/fn_80163270.cpp"),
        Object(Matching, "game/fn_801632fc.cpp"),
        Object(Matching, "game/fn_80163358.cpp"),
        Object(Matching, "game/fn_801633b4.cpp"),
        Object(Matching, "game/fn_80163410.cpp"),
        Object(Matching, "game/fn_80163464.cpp"),
        Object(Matching, "game/fn_801634c0.cpp"),
        Object(Matching, "game/fn_80163548.cpp"),
        Object(Matching, "game/fn_80163644.cpp"),
        Object(Matching, "game/fn_8016368c.cpp"),
        Object(Matching, "game/fn_80163738.cpp"),
        Object(Matching, "game/fn_80163794.cpp"),
        Object(Matching, "game/cvexxfeatureslinkevent_apply.cpp"),
        Object(Matching, "game/fn_80163888.cpp"),
        Object(Matching, "game/fn_801638e4.cpp"),
        Object(Matching, "game/fn_80163938.cpp"),
        Object(Matching, "game/fn_801639ec.cpp"),
        Object(Matching, "game/fn_80163a3c.cpp"),
        Object(Matching, "game/fn_80163a98.cpp"),
        Object(Matching, "game/fn_80163ad4.cpp"),
        Object(Matching, "game/fn_80163b00.cpp"),
        Object(Matching, "game/fn_80163b5c.cpp"),
        Object(Matching, "game/fn_80163bac.cpp"),
        Object(Matching, "game/fn_80163c2c.cpp"),
        Object(Matching, "game/fn_80163c68.cpp"),
        Object(Matching, "game/fn_80163c90.cpp"),
        Object(Matching, "game/fn_80163cec.cpp"),
        Object(Matching, "game/fn_80163d34.cpp"),
        Object(Matching, "game/fn_80163d90.cpp"),
        Object(Matching, "game/fn_80163dcc.cpp"),
        Object(Matching, "game/fn_80163e4c.cpp"),
        Object(Matching, "game/fn_80163ea8.cpp"),
        Object(Matching, "game/fn_80163ed4.cpp"),
        Object(Matching, "game/GameMaterial.cpp"),
        Object(Matching, "game/cgamematerial_apply2.cpp"),
        Object(Matching, "game/fn_80164024.cpp"),
        Object(Matching, "game/fn_80164050.cpp"),
        Object(Matching, "game/fn_80164058.cpp"),
        Object(Matching, "game/fn_80164074.cpp"),
        Object(Matching, "game/fn_801640bc.cpp"),
        Object(Matching, "game/fn_801640f8.cpp"),
        Object(Matching, "game/fn_80164128.cpp"),
        Object(Matching, "game/fn_80164148.cpp"),
        Object(Matching, "game/fn_80164168.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_8016527c.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_80165618.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_80165884.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_80165fb0.cpp"),
        Object(Matching, "game/fn_80166104.cpp"),
        Object(Matching, "game/fn_80166250.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_8016673c.cpp"),
        Object(Matching, "game/fn_801667e0.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_80166940.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_80166f18.cpp"),
        Object(Matching, "game/fn_80166f64.cpp"),
        Object(Matching, "game/fn_80166fb8.cpp"),
        Object(Matching, "game/fn_80167074.cpp"),
        Object(Matching, "game/fn_801670c4.cpp"),
        Object(Matching, "game/crecentplayerattacks_clear.cpp"),
        Object(Matching, "game/crecentplayerattacks_hasrecentvictim.cpp"),
        Object(Matching, "game/crecentplayerattacks_addrecentvictim.cpp"),
        Object(Matching, "game/fn_801671cc.cpp"),
        Object(Matching, "game/fn_80167288.cpp"),
        Object(Matching, "game/fn_80167398.cpp"),
        Object(Matching, "game/fn_801673d4.cpp"),
        Object(Matching, "game/fn_80167440.cpp"),
        Object(Matching, "game/fn_80167468.cpp"),
        Object(Matching, "game/cvexxfireballmode_isactive.cpp"),
        Object(Matching, "game/fn_80167504.cpp"),
        Object(Matching, "game/fn_80167510.cpp"),
        Object(Matching, "game/PlayerObject.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD"]),
        Object(Matching, "game/player_object_constants.cpp"),
        Object(Matching, "game/fn_80199674.cpp"),
        Object(Matching, "game/fn_80199780.cpp"),
        Object(Matching, "game/fn_80199878.cpp"),
        Object(Matching, "game/fn_80199978.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_80199ca8.cpp"),
        Object(Matching, "game/fn_80199ce0.cpp"),
        Object(Matching, "game/fn_80199d0c.cpp"),
        Object(Matching, "game/fn_80199d2c.cpp"),
        Object(Matching, "game/fn_80199d70.cpp"),
        Object(Matching, "game/fn_80199da8.cpp"),
        Object(Matching, "game/fn_80199dd8.cpp"),
        Object(Matching, "game/fn_80199df8.cpp"),
        Object(Matching, "game/fn_80199e7c.cpp"),
        Object(Matching, "game/fn_80199f04.cpp"),
        Object(Matching, "game/fn_80199fbc.cpp"),
        Object(Matching, "game/fn_8019a048.cpp"),
        Object(Matching, "game/fn_8019a074.cpp"),
        Object(Matching, "game/fn_8019a0b0.cpp"),
        Object(Matching, "game/fn_8019a0dc.cpp"),
        Object(Matching, "game/fn_8019a10c.cpp"),
        Object(Matching, "game/fn_8019a138.cpp"),
        Object(Matching, "game/fn_8019a14c.cpp"),
        Object(Matching, "game/fn_8019a194.cpp"),
        Object(Matching, "game/PlayerProxy.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_8019a480.cpp"),
        Object(Matching, "game/fn_8019a4dc.cpp"),
        Object(Matching, "game/crecentvictims_clear.cpp"),
        Object(Matching, "game/VexxAI.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/FallAwayGameReferee.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Referee.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/RingsGameReferee.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_801a1028.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_801a18cc.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/cvexxtextmessage_render.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/cvexxtextmessage_assignandformattext.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_801a2bbc.cpp"),
        Object(Matching, "game/fn_801a2c04.cpp"),
        Object(Matching, "game/spawn_19ctextmessagehandlerfpcc5colorp6cactoriiifpc5color.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_801a2df0.cpp"),
        Object(Matching, "game/fn_801a2e40.cpp"),
        Object(Matching, "game/fn_801a2eec.cpp"),
        Object(Matching, "game/fn_801a2ef8.cpp"),
        Object(Matching, "game/fn_801a2f10.cpp"),
        Object(Matching, "game/cvexxtextmessage_ct.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/cvexxtextmessage_setup.cpp"),
        Object(Matching, "game/fn_801a3124.cpp"),
        Object(Matching, "game/fn_801a31e8.cpp"),
        Object(Matching, "game/fn_801a3278.cpp"),
        Object(Matching, "game/fn_801a3284.cpp"),
        Object(Matching, "game/fn_801a32c8.cpp"),
        Object(Matching, "game/fn_801a32e0.cpp"),
        Object(Matching, "game/fn_801a32f8.cpp"),
        Object(Matching, "game/particle_formula_table.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_801aa3c0.cpp"),
        Object(Matching, "game/fn_801aa404.cpp"),
        Object(Matching, "game/fn_801aa428.cpp"),
        Object(Matching, "game/fn_801aa46c.cpp"),
        Object(Matching, "game/fn_801aa490.cpp"),
        Object(Matching, "game/fn_801aa4d4.cpp"),
        Object(Matching, "game/fn_801aa4f8.cpp"),
        Object(Matching, "game/fn_801aa534.cpp"),
        Object(Matching, "game/cinitialpositionbackdrop_updateposition.cpp"),
        Object(Matching, "game/fn_801aa608.cpp"),
        Object(Matching, "game/fn_801aa64c.cpp"),
        Object(Matching, "game/fn_801aa670.cpp"),
        Object(Matching, "game/fn_801aa6b4.cpp"),
        Object(Matching, "game/SkyColorSphere.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/StarField.cpp"),
        Object(Matching, "game/Sun.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/JinxedCamera.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_801acd80.cpp"),
        Object(Matching, "game/MiniGameCameraBehavior.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/fn_801ade40.cpp"),
        Object(Matching, "game/mini_game_camera_setup.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Mummy.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Sumo.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Yabu.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/BlastBug.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/BoulderDasher.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_creature_mode_speeds.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_creature_mode_times.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_creature_update.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_creature_mode_choice.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_creature_turning.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_creature_movement.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_creature_contact.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_creature_free_way.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_creature_base_modes.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_cwhisper_snicker.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_cyabuguard.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_cyabuguarddog.cpp"),
        Object(Matching, "game/enemies_ccreature_core.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_projectile_throw.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Flemblossom.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Flopper.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Flymbee.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/GeneralAi.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/GooBeast.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/HobbleTrod.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Hulk.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Krunk.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Moddax.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Podling.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Puggle.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Rex.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/ShadowCreep.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/ShadowMinion.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Shark.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Sliph.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Snuffle.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/TikTok.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Whisper.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/YabuGuard.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_respawner_update.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_respawner_tracker_proxy.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/dialog_background_slide.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/countdown_slide_update.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/countdown_display_create.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/countdown_display.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/countdown_display_end.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/countdown_display_render.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/wall_climber_collision.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/wall_climber.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_wallclimber.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/mascot_inventory.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/player_climb_drift.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/player_climb_hands.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/player_climb_bar_input.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/player_climb_update.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/player_climb.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/FallAwayGameAI.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/JinxedMiniGameAI.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/RingsGameAI.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/MotionBlurFullscreenEffectPS2.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/PrismEdgedBlurFullscreenEffectPS2.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/RadialBlurFullscreenEffectPS2.cpp", extra_cflags=["-mps-float"]),
        Object(NonMatching, "game/shimmer_effect_draw.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/shimmer_effect.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/snapshot_filter_reset.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/SnapshotEffectPS2.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/suck_hole_effect.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/water_warp.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/frame_store.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/portal_renderer.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/mesh_iff_loader.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/quad_renderer.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/static_mesh_resource.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/ribbon_batch.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/water_resource.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/platform_messages.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/render_stage.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/ps2_material_and_shadow_managers.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/ps2_system_install.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/enemies_world_combat_tail.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/ps2_fog_manager.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/dynamic_mesh_morph_targets.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/ps2_alpha_manager.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/ps2_streaming_video.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/thp_player.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/thp_draw.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/bucket_page.cpp"),
            Object(Matching, "game/bucket_core.cpp"),
            Object(Matching, "game/bucket_available.cpp"),
            Object(Matching, "game/bucket_reset.cpp"),
            Object(Matching, "game/hud_ui_overlay_suite.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/engine_actors_animations.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/water_mesh_simulation.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/camera_behavior_follow.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/post_processing_effects.cpp"),
            Object(Matching, "game/blocking_collision_timer.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/effect_timer.cpp"),
            Object(Matching, "game/fn_8021922C.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/fn_8021929C.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/fn_80219344.cpp"),
            Object(Matching, "game/sdk_thp_dec.cpp", toolchain_version=sdk_mtx_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_thp_audio.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/particle_effects_simulation.cpp"),
            Object(Matching, "game/stl_containers_debug_tail.cpp"),
            Object(Matching, "game/fn_802213BC.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/container_name_members.cpp"),
            Object(Matching, "game/fn_80222684.cpp"),
            Object(Matching, "game/container_vector_members.cpp"),
            Object(Matching, "game/fn_802232CC.cpp"),
            Object(Matching, "game/container_actor_members.cpp"),
            Object(Matching, "game/resource_pak_manager.cpp"),
            Object(Matching, "game/fn_80227A94.cpp"),
            Object(Matching, "game/resource_pak_release.cpp"),
            Object(Matching, "game/resource_handle_members.cpp"),
            Object(Matching, "game/resource_manager_entries.cpp"),
            Object(Matching, "game/nav_data_traversal.cpp"),
            Object(Matching, "game/fn_8022b8e0.cpp"),
            Object(Matching, "game/link_event_destructors.cpp"),
            Object(Matching, "game/spatial_partition_trees.cpp"),
            Object(Matching, "game/lightning_navlink_quaternion.cpp"),
            Object(Matching, "game/engine_quaternion_spline_trees.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/engine_actor_list_clear_bridge.cpp"),
            Object(Matching, "game/engine_actor_list_begin_bridge.cpp"),
            Object(Matching, "game/actor_inlines.cpp"),
            Object(Matching, "game/actor_grid_inlines.cpp"),
            Object(Matching, "game/actor_type_inlines.cpp"),
            Object(Matching, "game/actor_type_list_inlines.cpp"),
            Object(Matching, "game/light_inlines.cpp"),
            Object(Matching, "game/lightning_inlines.cpp"),
            Object(Matching, "game/portal_inlines.cpp"),
            Object(Matching, "game/prop_inlines.cpp"),
            Object(Matching, "game/region_inlines.cpp"),
            Object(Matching, "game/render_grid_inlines.cpp"),
            Object(Matching, "game/spring_manager_inlines.cpp"),
            Object(Matching, "game/text_message_inlines.cpp"),
            Object(Matching, "game/widget_inlines.cpp"),
            Object(Matching, "game/skeleton_inlines.cpp"),
            Object(Matching, "game/mesh_vector_inlines.cpp"),
            Object(Matching, "game/bit_stream_read.cpp"),
            Object(Matching, "game/mesh_inlines.cpp"),
            Object(Matching, "game/engine_audio_render_context_suite.cpp"),
            Object(Matching, "game/simple_particle.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/engine_audio_containers_suite.cpp"),
            Object(Matching, "game/engine_bucket_allocator_bridge.cpp"),
            Object(Matching, "game/fn_80250488.cpp"),
            Object(Matching, "game/input_event_bindings.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/engine_safe_ptr_bridge.cpp"),
            Object(Matching, "game/minigame_container_copies.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/minigame_camera_list_copies.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/yabu_actor_list_copies.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/engine_level_runtime_tail.cpp", extra_cflags=["-mps-float"]),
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
    from tools.generate_dashboard import main as generate_dashboard
    generate_dashboard()
else:
    sys.exit("Unknown mode: " + args.mode)
