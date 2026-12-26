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
            Object(Matching, "game/x_plus.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/container_vector_copies.cpp"),
            Object(Matching, "game/sn_console_write.cpp", extra_cflags=["-G8"]),
            Object(Matching, "game/sn_debugger_stub.cpp"),
            Object(Matching, "game/sn_heap_grow.cpp", extra_cflags=["-G8"]),
            Object(Matching, "game/sn_runtime_helpers.cpp"),
            Object(Matching, "game/sn_va_arg.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/GC_Engine.cpp", extra_cflags=["-mps-float", "-finline-functions", "-DMATCHING_BUILD"]),
            Object(Matching, "game/GC_Font.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/GC_Input.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/GC_MemoryCard.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/SetZLimits.cpp"),
            # Retail view TUs reserve paired-single FPR stack space with -mps-float.
            Object(Matching, "game/view.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/GC_Draw.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/engine_states.cpp"),
            Object(Matching, "game/snapshot_effect.cpp"),
            Object(Matching, "game/x_std.cpp"),
            Object(Matching, "game/x_std_string.cpp"),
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
            Object(Matching, "game/platform_gc_dvd_subsystem_suite.cpp"),
            Object(Matching, "game/GC_Video.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/GC_VRAM.cpp"),
            Object(Matching, "game/accum_timer.cpp"),
            Object(Matching, "game/INPUTQ.cpp"),
            Object(Matching, "game/E_SMem.cpp"),
            Object(Matching, "game/text_console.cpp"),
            Object(Matching, "game/AudioInstance.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/MorphResourceManager.cpp", extra_cflags=["-mps-float"], table_units=["game/MorphResourceManager_table.cpp"]),
            Object(Matching, "game/MorphResourceManager_table.cpp", source="game/MorphResourceManager.cpp", is_table=True),
            Object(Matching, "game/ResourceCacheManager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/TextureResourceManager.cpp", extra_cflags=["-mps-float"], table_units=["game/TextureResourceManager_table.cpp"]),
            Object(Matching, "game/TextureResourceManager_table.cpp", source="game/TextureResourceManager.cpp", is_table=True),
            Object(Matching, "game/IndexedStringGroup.cpp"),
            Object(Matching, "game/Calculator.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/BitArray.cpp"),
            Object(Matching, "game/TextFile.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/debug_channels.cpp"),
            Object(Matching, "game/Font.cpp", extra_cflags=["-mps-float"], table_units=["game/Font_table.cpp"]),
            Object(Matching, "game/Font_table.cpp", source="game/Font.cpp", is_table=True),
            Object(Matching, "game/GeneralClock.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Iff.cpp"),
            Object(Matching, "game/Intersection.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/SchizoRotation.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/PlainTextFileParser.cpp", table_units=["game/PlainTextFileParser_table.cpp"]),
            Object(Matching, "game/PlainTextFileParser_table.cpp", source="game/PlainTextFileParser.cpp", is_table=True),
            Object(Matching, "game/Trajectory.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_collision_response.cpp", extra_cflags=["-mps-float"]),
            Object(NonMatching, "game/actor_hierarchy_behavior_suite.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Actor.cpp", extra_cflags=["-mps-float"], table_units=["game/Actor_table.cpp"]),
            Object(Matching, "game/Actor_table.cpp", source="game/Actor.cpp", is_table=True),
            Object(Matching, "game/actor_constants.cpp"),
            Object(Matching, "game/ActorCreation.cpp"),
            Object(Matching, "game/ActorGrid.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/ActorJoystickInfo.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/ActorModeDetails.cpp", extra_cflags=["-mps-float"], table_units=["game/ActorModeDetails_table.cpp"]),
            Object(Matching, "game/ActorModeDetails_table.cpp", source="game/ActorModeDetails.cpp", is_table=True),
            Object(Matching, "game/ActorTypeInfo.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/ActorTypeList.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Camera.cpp", extra_cflags=["-mps-float"], table_units=["game/Camera_table.cpp"]),
            Object(Matching, "game/Camera_table.cpp", source="game/Camera.cpp", is_table=True),
            Object(Matching, "game/Deity.cpp", extra_cflags=["-mps-float"], table_units=["game/Deity_table.cpp"]),
            Object(Matching, "game/Deity_table.cpp", source="game/Deity.cpp", is_table=True),
            Object(Matching, "game/Light.cpp", extra_cflags=["-mps-float"], table_units=["game/Light_table.cpp"]),
            Object(Matching, "game/Light_table.cpp", source="game/Light.cpp", is_table=True),
            Object(Matching, "game/LightningBolt.cpp", extra_cflags=["-mps-float"], table_units=["game/LightningBolt_table.cpp"]),
            Object(Matching, "game/LightningBolt_table.cpp", source="game/LightningBolt.cpp", is_table=True),
            Object(Matching, "game/Microphone.cpp", extra_cflags=["-mps-float"], table_units=["game/Microphone_table.cpp"]),
            Object(Matching, "game/Microphone_table.cpp", source="game/Microphone.cpp", is_table=True),
            Object(Matching, "game/particle_glue.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/pickup.cpp", extra_cflags=["-mps-float"], table_units=["game/pickup_table.cpp"]),
            Object(Matching, "game/pickup_table.cpp", source="game/pickup.cpp", is_table=True),
            Object(NonMatching, "game/Portal.cpp", extra_cflags=["-mps-float"], table_units=["game/Portal_table.cpp"]),
            Object(Matching, "game/Portal_table.cpp", source="game/Portal.cpp", is_table=True),
            Object(Matching, "game/Prop.cpp", extra_cflags=["-mps-float"], table_units=["game/Prop_table.cpp"]),
            Object(Matching, "game/Prop_table.cpp", source="game/Prop.cpp", is_table=True),
            Object(Matching, "game/Region.cpp", extra_cflags=["-mps-float"], table_units=["game/Region_table.cpp"]),
            Object(Matching, "game/Region_table.cpp", source="game/Region.cpp", is_table=True),
            Object(Matching, "game/RenderOptimizer.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/ScreenFlash.cpp", extra_cflags=["-mps-float"], table_units=["game/ScreenFlash_table.cpp"]),
            Object(Matching, "game/ScreenFlash_table.cpp", source="game/ScreenFlash.cpp", is_table=True),
            Object(Matching, "game/ScreenShake.cpp", extra_cflags=["-mps-float"], table_units=["game/ScreenShake_table.cpp"]),
            Object(Matching, "game/ScreenShake_table.cpp", source="game/ScreenShake.cpp", is_table=True),
            Object(Matching, "game/SpringManager.cpp", extra_cflags=["-mps-float"], table_units=["game/SpringManager_table.cpp"]),
            Object(Matching, "game/SpringManager_table.cpp", source="game/SpringManager.cpp", is_table=True),
            Object(Matching, "game/SpringSystem.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/CommonSelectMenu.cpp", extra_cflags=["-mps-float"], table_units=["game/CommonSelectMenu_table.cpp"]),
            Object(Matching, "game/CommonSelectMenu_table.cpp", source="game/CommonSelectMenu.cpp", is_table=True),
            Object(Matching, "game/VideoActor.cpp", extra_cflags=["-mps-float"], table_units=["game/VideoActor_table.cpp"]),
            Object(Matching, "game/VideoActor_table.cpp", source="game/VideoActor.cpp", is_table=True),
            Object(Matching, "game/WaterActor.cpp", extra_cflags=["-mps-float"], table_units=["game/WaterActor_table.cpp"]),
            Object(Matching, "game/WaterActor_table.cpp", source="game/WaterActor.cpp", is_table=True),
            Object(Matching, "game/Widget.cpp", extra_cflags=["-mps-float"], table_units=["game/Widget_table.cpp"]),
            Object(Matching, "game/Widget_table.cpp", source="game/Widget.cpp", is_table=True),
            Object(Matching, "game/AlphaManager.cpp", extra_cflags=["-mps-float"], table_units=["game/AlphaManager_table.cpp"]),
            Object(Matching, "game/AlphaManager_table.cpp", source="game/AlphaManager.cpp", is_table=True),
            Object(Matching, "game/Anim.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/AnimationCompressor.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/anim_file_ids.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/AnimTimer.cpp", extra_cflags=["-mps-float"], table_units=["game/AnimTimer_table.cpp"]),
            Object(Matching, "game/AnimTimer_table.cpp", source="game/AnimTimer.cpp", is_table=True),
            Object(Matching, "game/Geometry.cpp", extra_cflags=["-mps-float"], table_units=["game/Geometry_table.cpp"]),
            Object(Matching, "game/Geometry_table.cpp", source="game/Geometry.cpp", is_table=True),
            Object(Matching, "game/Mesh.cpp", extra_cflags=["-mps-float"], table_units=["game/Mesh_Mesh_table.cpp", "game/Mesh_MeshResource_table.cpp"]),
            Object(Matching, "game/Mesh_Mesh_table.cpp", source="game/Mesh.cpp", is_table=True),
            Object(Matching, "game/Mesh_MeshResource_table.cpp", source="game/Mesh.cpp", is_table=True),
            Object(Matching, "game/Morph.cpp", extra_cflags=["-mps-float"], table_units=["game/Morph_table.cpp"]),
            Object(Matching, "game/Morph_table.cpp", source="game/Morph.cpp", is_table=True),
            Object(Matching, "game/SplittingPlanes.cpp"),
            # Both update methods reserve eight extra bytes per saved FPR.
            Object(Matching, "game/TimeEvents.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/UncompressedAnimation.cpp"),
                                    Object(Matching, "game/hud_glyph_render.cpp"),
            Object(Matching, "game/VexxDeity.cpp", table_units=["game/VexxDeity_table.cpp"]),
            Object(Matching, "game/VexxDeity_table.cpp", source="game/VexxDeity.cpp", is_table=True),
            Object(Matching, "game/AstaniTranslatingText.cpp", extra_cflags=["-mps-float"], table_units=["game/AstaniTranslatingText_table.cpp"]),
            Object(Matching, "game/AstaniTranslatingText_table.cpp", source="game/AstaniTranslatingText.cpp", is_table=True),
            Object(Matching, "game/GameHUD.cpp", extra_cflags=["-mps-float"], table_units=["game/GameHUD_GameHUD_table.cpp", "game/GameHUD_HudProxy_table.cpp"]),
            Object(Matching, "game/GameHUD_GameHUD_table.cpp", source="game/GameHUD.cpp", is_table=True),
            Object(Matching, "game/GameHUD_HudProxy_table.cpp", source="game/GameHUD.cpp", is_table=True),
            Object(Matching, "game/ActorChannelConnections.cpp"),
            Object(Matching, "game/ActorDrawInfo.cpp"),
            Object(Matching, "game/ActorHealth.cpp"),
            Object(Matching, "game/ActorKeySequence.cpp"),
            Object(Matching, "game/ActorMotion.cpp"),
            Object(Matching, "game/ActorShadow.cpp"),
            Object(Matching, "game/ActorSpecialties.cpp"),
            Object(Matching, "game/ActorTimers.cpp"),
            Object(Matching, "game/ActorUpdateInfo.cpp"),
            Object(Matching, "game/AutoSpin.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Behaviour.cpp", extra_cflags=["-mps-float"], table_units=["game/Behaviour_table.cpp"]),
            Object(Matching, "game/Behaviour_table.cpp", source="game/Behaviour.cpp", is_table=True),
            Object(Matching, "game/BounceBehaviour.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/ChannelChangeBehaviour.cpp", extra_cflags=["-mps-float"], table_units=["game/ChannelChangeBehaviour_table.cpp"]),
            Object(Matching, "game/ChannelChangeBehaviour_table.cpp", source="game/ChannelChangeBehaviour.cpp", is_table=True),
            Object(Matching, "game/Counters.cpp"),
            Object(Matching, "game/DamageBehaviour.cpp"),
            Object(Matching, "game/GroundStepper.cpp"),
            Object(Matching, "game/Interest.cpp"),
            Object(Matching, "game/Inventory.cpp", table_units=["game/Inventory_table.cpp"]),
            Object(Matching, "game/Inventory_table.cpp", source="game/Inventory.cpp", is_table=True),
            Object(Matching, "game/MachineConnection.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/MoveBehaviour.cpp", extra_cflags=["-mps-float"], table_units=["game/MoveBehaviour_table.cpp"]),
            Object(Matching, "game/MoveBehaviour_table.cpp", source="game/MoveBehaviour.cpp", is_table=True),
            Object(Matching, "game/PathFollower.cpp", extra_cflags=["-mps-float"], table_units=["game/PathFollower_table.cpp"]),
            Object(Matching, "game/PathFollower_table.cpp", source="game/PathFollower.cpp", is_table=True),
            Object(Matching, "game/PlatformBehaviour.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/TurnBehaviour.cpp", extra_cflags=["-mps-float"], table_units=["game/TurnBehaviour_table.cpp"]),
            Object(Matching, "game/TurnBehaviour_table.cpp", source="game/TurnBehaviour.cpp", is_table=True),
            Object(Matching, "game/BlendedCamera.cpp", extra_cflags=["-mps-float"], table_units=["game/BlendedCamera_table.cpp"]),
            Object(Matching, "game/BlendedCamera_table.cpp", source="game/BlendedCamera.cpp", is_table=True),
            Object(Matching, "game/CameraBehavior.cpp", extra_cflags=["-mps-float"], table_units=["game/CameraBehavior_table.cpp"]),
            Object(Matching, "game/CameraBehavior_table.cpp", source="game/CameraBehavior.cpp", is_table=True),
            Object(Matching, "game/follow_camera_parameters.cpp"),
            Object(Matching, "game/CameraParms.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/player_action_value.cpp"),
            Object(Matching, "game/CActorAssociates.cpp"),
            Object(Matching, "game/CActorAssociates_destroy.cpp"),
            Object(Matching, "game/GroundInfo.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/OctreeCollisionPart.cpp", extra_cflags=["-mps-float"], table_units=["game/OctreeCollisionPart_table.cpp"]),
            Object(Matching, "game/OctreeCollisionPart_table.cpp", source="game/OctreeCollisionPart.cpp", is_table=True),
            Object(Matching, "game/SphereCollisionPart.cpp", extra_cflags=["-mps-float"], table_units=["game/SphereCollisionPart_table.cpp"]),
            Object(Matching, "game/SphereCollisionPart_table.cpp", source="game/SphereCollisionPart.cpp", is_table=True),
            Object(Matching, "game/CDamageInfo.cpp"),
            Object(Matching, "game/CameraCircleBehavior.cpp", extra_cflags=["-mps-float"], table_units=["game/CameraCircleBehavior_table.cpp"]),
            Object(Matching, "game/CameraCircleBehavior_table.cpp", source="game/CameraCircleBehavior.cpp", is_table=True),
            Object(Matching, "game/CameraPathBehavior.cpp", extra_cflags=["-mps-float"], table_units=["game/CameraPathBehavior_table.cpp"]),
            Object(Matching, "game/CameraPathBehavior_table.cpp", source="game/CameraPathBehavior.cpp", is_table=True),
            Object(Matching, "game/CameraPointAttractBehavior.cpp", extra_cflags=["-mps-float"], table_units=["game/CameraPointAttractBehavior_table.cpp"]),
            Object(Matching, "game/CameraPointAttractBehavior_table.cpp", source="game/CameraPointAttractBehavior.cpp", is_table=True),
            Object(Matching, "game/ThirdPersonCamera.cpp", extra_cflags=["-mps-float"], table_units=["game/ThirdPersonCamera_table.cpp"]),
            Object(Matching, "game/ThirdPersonCamera_table.cpp", source="game/ThirdPersonCamera.cpp", is_table=True),
            Object(Matching, "game/CameraVectorBehavior.cpp", extra_cflags=["-mps-float"], table_units=["game/CameraVectorBehavior_table.cpp"]),
            Object(Matching, "game/CameraVectorBehavior_table.cpp", source="game/CameraVectorBehavior.cpp", is_table=True),
            Object(Matching, "game/Collision.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/CollisionGeometry.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/CollisionOctree.cpp", extra_cflags=["-mps-float"], table_units=["game/CollisionOctree_table.cpp"]),
            Object(Matching, "game/CollisionOctree_table.cpp", source="game/CollisionOctree.cpp", is_table=True),
            Object(Matching, "game/CollisionPart.cpp", table_units=["game/CollisionPart_table.cpp"]),
            Object(Matching, "game/CollisionPart_table.cpp", source="game/CollisionPart.cpp", is_table=True),
            Object(Matching, "game/CollisionSubspace.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/CylinderCollisionPart.cpp", table_units=["game/CylinderCollisionPart_table.cpp"]),
            Object(Matching, "game/CylinderCollisionPart_table.cpp", source="game/CylinderCollisionPart.cpp", is_table=True),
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
            Object(Matching, "game/crt_locale.c"),
            Object(Matching, "game/crt_impure.c"),
            Object(Matching, "game/crt_ctype.c"),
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
            Object(Matching, "game/Game.cpp", extra_cflags=["-mps-float"], table_units=["game/Game_table.cpp"]),
            Object(Matching, "game/Game_table.cpp", source="game/Game.cpp", is_table=True),
            Object(Matching, "game/game_allocator.cpp"),
            Object(Matching, "game/game_controllers_front.cpp", table_units=["game/game_controllers_front_table.cpp"]),
            Object(Matching, "game/game_controllers_front_table.cpp", source="game/game_controllers_front.cpp", is_table=True),
            Object(Matching, "game/GameControllers.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/GameSettings.cpp", table_units=["game/GameSettings_table.cpp"]),
            Object(Matching, "game/GameSettings_table.cpp", source="game/GameSettings.cpp", is_table=True),
            Object(Matching, "game/HostInfo.cpp"),
            Object(Matching, "game/TreeFileManager.cpp"),
            Object(Matching, "game/History.cpp", extra_cflags=["-mps-float"], table_units=["game/History_table.cpp"]),
            Object(Matching, "game/History_table.cpp", source="game/History.cpp", is_table=True),
            Object(NonMatching, "game/scene_level_management_suite.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/level_tail.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/level_inline_functions.cpp", table_units=["game/level_inline_functions_table.cpp"]),
            Object(Matching, "game/level_inline_functions_table.cpp", source="game/level_inline_functions.cpp", is_table=True),
            Object(Matching, "game/level_constants.cpp"),
            Object(Matching, "game/LevelFragments.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/ParticleContainer.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/PreCacheManager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Link.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/LinkCause.cpp", extra_cflags=["-mps-float"], table_units=["game/LinkCause_table.cpp"]),
            Object(Matching, "game/LinkCause_table.cpp", source="game/LinkCause.cpp", is_table=True),
            Object(Matching, "game/LinkConditional.cpp", extra_cflags=["-mps-float"], table_units=["game/LinkConditional_table.cpp"]),
            Object(Matching, "game/LinkConditional_table.cpp", source="game/LinkConditional.cpp", is_table=True),
            Object(Matching, "game/LinkEvent.cpp", extra_cflags=["-mps-float"], table_units=["game/LinkEvent_table.cpp"]),
            Object(Matching, "game/LinkEvent_table.cpp", source="game/LinkEvent.cpp", is_table=True),
            Object(Matching, "game/link_event_names.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/PostEffectLinkEvents.cpp", extra_cflags=["-mps-float"], table_units=["game/PostEffectLinkEvents_table.cpp"]),
            Object(Matching, "game/PostEffectLinkEvents_table.cpp", source="game/PostEffectLinkEvents.cpp", is_table=True),
            Object(Matching, "game/PredefinedLinkCauses.cpp", extra_cflags=["-mps-float"], table_units=["game/PredefinedLinkCauses_table.cpp"]),
            Object(Matching, "game/PredefinedLinkCauses_table.cpp", source="game/PredefinedLinkCauses.cpp", is_table=True),
            Object(Matching, "game/PredefinedLinkConditionals.cpp", extra_cflags=["-mps-float"], table_units=["game/PredefinedLinkConditionals_table.cpp"]),
            Object(Matching, "game/PredefinedLinkConditionals_table.cpp", source="game/PredefinedLinkConditionals.cpp", is_table=True),
            Object(Matching, "game/PredefinedLinkEvents.cpp", extra_cflags=["-mps-float"], table_units=["game/PredefinedLinkEvents_table.cpp"]),
            Object(Matching, "game/PredefinedLinkEvents_table.cpp", source="game/PredefinedLinkEvents.cpp", is_table=True),
            Object(Matching, "game/AmbientVolumeManager.cpp", extra_cflags=["-mps-float"], table_units=["game/AmbientVolumeManager_table.cpp"]),
            Object(Matching, "game/AmbientVolumeManager_table.cpp", source="game/AmbientVolumeManager.cpp", is_table=True),
            Object(Matching, "game/Material.cpp", extra_cflags=["-mps-float"], table_units=["game/Material_table.cpp"]),
            Object(Matching, "game/Material_table.cpp", source="game/Material.cpp", is_table=True),
            Object(Matching, "game/MaterialManager.cpp", extra_cflags=["-mps-float"], table_units=["game/MaterialManager_table.cpp"]),
            Object(Matching, "game/MaterialManager_table.cpp", source="game/MaterialManager.cpp", is_table=True),
            Object(Matching, "game/NavData.cpp", extra_cflags=["-mps-float"], table_units=["game/NavData_table.cpp"]),
            Object(Matching, "game/NavData_table.cpp", source="game/NavData.cpp", is_table=True),
            Object(Matching, "game/NavLink.cpp", extra_cflags=["-mps-float"], table_units=["game/NavLink_table.cpp"]),
            Object(Matching, "game/NavLink_table.cpp", source="game/NavLink.cpp", is_table=True),
            Object(Matching, "game/NavNode.cpp", extra_cflags=["-mps-float"], table_units=["game/NavNode_table.cpp"]),
            Object(Matching, "game/NavNode_table.cpp", source="game/NavNode.cpp", is_table=True),
            Object(Matching, "game/BasePath.cpp", extra_cflags=["-mps-float"], table_units=["game/BasePath_table.cpp"]),
            Object(Matching, "game/BasePath_table.cpp", source="game/BasePath.cpp", is_table=True),
            Object(Matching, "game/PathNode.cpp", extra_cflags=["-mps-float"], table_units=["game/PathNode_table.cpp"]),
            Object(Matching, "game/PathNode_table.cpp", source="game/PathNode.cpp", is_table=True),
            Object(Matching, "game/PerformanceGroups.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/BasicPhysics.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/MotionBlurFullscreenEffect.cpp", extra_cflags=["-mps-float"], table_units=["game/MotionBlurFullscreenEffect_table.cpp"]),
            Object(Matching, "game/MotionBlurFullscreenEffect_table.cpp", source="game/MotionBlurFullscreenEffect.cpp", is_table=True),
            Object(Matching, "game/PostEffects.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/PostProcessing.cpp", extra_cflags=["-mps-float"], table_units=["game/PostProcessing_table.cpp"]),
            Object(Matching, "game/PostProcessing_table.cpp", source="game/PostProcessing.cpp", is_table=True),
            Object(Matching, "game/PrismEdgedBlurFullscreenEffect.cpp", extra_cflags=["-mps-float"], table_units=["game/PrismEdgedBlurFullscreenEffect_table.cpp"]),
            Object(Matching, "game/PrismEdgedBlurFullscreenEffect_table.cpp", source="game/PrismEdgedBlurFullscreenEffect.cpp", is_table=True),
            Object(Matching, "game/RadialBlurFullscreenEffect.cpp", extra_cflags=["-mps-float"], table_units=["game/RadialBlurFullscreenEffect_table.cpp"]),
            Object(Matching, "game/RadialBlurFullscreenEffect_table.cpp", source="game/RadialBlurFullscreenEffect.cpp", is_table=True),
            Object(Matching, "game/SuckHoleFullscreenEffect.cpp", extra_cflags=["-mps-float"], table_units=["game/SuckHoleFullscreenEffect_table.cpp"]),
            Object(Matching, "game/SuckHoleFullscreenEffect_table.cpp", source="game/SuckHoleFullscreenEffect.cpp", is_table=True),
            Object(Matching, "game/WaterWarpFullscreenEffect.cpp", extra_cflags=["-mps-float"], table_units=["game/WaterWarpFullscreenEffect_table.cpp"]),
            Object(Matching, "game/WaterWarpFullscreenEffect_table.cpp", source="game/WaterWarpFullscreenEffect.cpp", is_table=True),
            Object(Matching, "game/SoundInfo.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/SoundManager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Sounds.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/TextGroups.cpp"),
            Object(Matching, "game/Visibility.cpp"),
            Object(Matching, "game/actor_8008417c.cpp", table_units=["game/actor_8008417c_table.cpp"]),
            Object(Matching, "game/actor_8008417c_table.cpp", source="game/actor_8008417c.cpp", is_table=True),
            Object(Matching, "game/StreamingVideoManager.cpp", extra_cflags=["-mps-float"], table_units=["game/StreamingVideoManager_table.cpp"]),
            Object(Matching, "game/StreamingVideoManager_table.cpp", source="game/StreamingVideoManager.cpp", is_table=True),
            Object(Matching, "game/material_params_8008459c.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/MemoryUnitManager.cpp"),
            Object(Matching, "game/input_manager_tables.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/InputManager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/EffectSys.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Emit.cpp", extra_cflags=["-mps-float"], table_units=["game/Emit_table.cpp"]),
            Object(Matching, "game/Emit_table.cpp", source="game/Emit.cpp", is_table=True),
            Object(Matching, "game/LoadParticle.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/PartDef.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Particle.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD"], table_units=["game/Particle_table.cpp"]),
            Object(Matching, "game/Particle_table.cpp", source="game/Particle.cpp", is_table=True),
            Object(Matching, "game/ParticleFormulaHandler.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/ParticleSystem.cpp", extra_cflags=["-mps-float"], table_units=["game/ParticleSystem_table.cpp"]),
            Object(Matching, "game/ParticleSystem_table.cpp", source="game/ParticleSystem.cpp", is_table=True),
            Object(Matching, "game/ParticleSystemMemory.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/RenderParticleTable.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/RenderSwooshTable.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/SimpleParticle.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/SwooshParticle.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/SwooshManager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/SwooshSystem.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/AnimationResourceManager.cpp", extra_cflags=["-mps-float"], table_units=["game/AnimationResourceManager_table.cpp"]),
            Object(Matching, "game/AnimationResourceManager_table.cpp", source="game/AnimationResourceManager.cpp", is_table=True),
            Object(Matching, "game/GeometryResourceManager.cpp", extra_cflags=["-mps-float"], table_units=["game/GeometryResourceManager_table.cpp"]),
            Object(Matching, "game/GeometryResourceManager_table.cpp", source="game/GeometryResourceManager.cpp", is_table=True),
            Object(Matching, "game/memory_hierarchy.cpp", table_units=["game/memory_hierarchy_table.cpp"]),
            Object(Matching, "game/memory_hierarchy_table.cpp", source="game/memory_hierarchy.cpp", is_table=True),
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
            Object(Matching, "game/x_memcpy.cpp"),

            Object(Matching, "game/audio_spu_memory.cpp"),
            Object(Matching, "game/ItemInstancePairManager.cpp"),
            Object(Matching, "game/ItemObject.cpp", table_units=["game/ItemObject_table.cpp"]),
            Object(Matching, "game/ItemObject_table.cpp", source="game/ItemObject.cpp", is_table=True),
            Object(Matching, "game/Layer2.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/audio_platform.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/audio_sample_manager.cpp"),
            Object(Matching, "game/sdk_ai.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_ar.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_arq.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_axfx_reverb.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_axfx.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/sdk_mix.cpp", toolchain_version=sdk_toolchain, cflags=cflags_sdk),
            Object(Matching, "game/crt_malloc.cpp"),
            Object(Matching, "game/crt_errno.c"),
            Object(Matching, "game/libm_powf.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/libm_sqrtf.c", toolchain_version=library_toolchain, cflags=cflags_libm),
            Object(Matching, "game/crt_exception.c"),
            Object(Matching, "game/JinxedGame.cpp", extra_cflags=["-mps-float"], table_units=["game/JinxedGame_table.cpp"]),
            Object(Matching, "game/JinxedGame_table.cpp", source="game/JinxedGame.cpp", is_table=True),
            Object(Matching, "game/JinxedLevel.cpp", extra_cflags=["-mps-float"], table_units=["game/JinxedLevel_table.cpp"]),
            Object(Matching, "game/JinxedLevel_table.cpp", source="game/JinxedLevel.cpp", is_table=True),
            Object(Matching, "game/LevelEntryTasks.cpp"),
            Object(Matching, "game/MascotSavedGame.cpp"),
            Object(Matching, "game/ResourceNames.cpp"),
            Object(Matching, "game/jinxed_world_actor.cpp"),
            Object(Matching, "game/VexxAllocator.cpp", table_units=["game/VexxAllocator_table.cpp"]),
            Object(Matching, "game/VexxAllocator_table.cpp", source="game/VexxAllocator.cpp", is_table=True),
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
            Object(Matching, "game/DebugEventCounters.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/game_language_settings.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/DebugRenderCounters.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/TimedDebugMessage.cpp", extra_cflags=["-mps-float"], table_units=["game/TimedDebugMessage_table.cpp"]),
            Object(Matching, "game/TimedDebugMessage_table.cpp", source="game/TimedDebugMessage.cpp", is_table=True),
            Object(Matching, "game/Fonts.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Rendering.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Fog.cpp", extra_cflags=["-mps-float"], table_units=["game/Fog_table.cpp"]),
            Object(Matching, "game/Fog_table.cpp", source="game/Fog.cpp", is_table=True),
            Object(Matching, "game/ActorInstanceValues.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/tree_file.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Languages.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/actor_tree.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/HotPoints.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Materials.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Performance.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/AngularPhysics.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/FloatingPhysics.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Effect.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/EmitDef.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/EmitSimple.cpp", extra_cflags=["-mps-float"], table_units=["game/EmitSimple_table.cpp"]),
            Object(Matching, "game/EmitSimple_table.cpp", source="game/EmitSimple.cpp", is_table=True),
            Object(Matching, "game/particle_paths.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/PPStatBuffer.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/SpawnParticle.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/DefraggingMemoryManager.cpp", extra_cflags=["-mps-float"], table_units=["game/DefraggingMemoryManager_table.cpp"]),
            Object(Matching, "game/DefraggingMemoryManager_table.cpp", source="game/DefraggingMemoryManager.cpp", is_table=True),
            Object(Matching, "game/aux_defragging_memory_manager.cpp", extra_cflags=["-mps-float"], table_units=["game/aux_defragging_memory_manager_table.cpp"]),
            Object(Matching, "game/aux_defragging_memory_manager_table.cpp", source="game/aux_defragging_memory_manager.cpp", is_table=True),
            Object(Matching, "game/BitInStream.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/CompiledTextPart.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/EventCounter.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Parser.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/RenderCounter.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/sphere.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/NamedItemSearchTree.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/ScreenSprite.cpp", extra_cflags=["-mps-float"], table_units=["game/ScreenSprite_table.cpp"]),
            Object(Matching, "game/ScreenSprite_table.cpp", source="game/ScreenSprite.cpp", is_table=True),
            Object(Matching, "game/AnimLink.cpp", extra_cflags=["-mps-float"], table_units=["game/AnimLink_table.cpp"]),
            Object(Matching, "game/AnimLink_table.cpp", source="game/AnimLink.cpp", is_table=True),
            Object(Matching, "game/BoxCollisionPart.cpp", extra_cflags=["-mps-float"], table_units=["game/BoxCollisionPart_table.cpp"]),
            Object(Matching, "game/BoxCollisionPart_table.cpp", source="game/BoxCollisionPart.cpp", is_table=True),
            Object(Matching, "game/x_bitmap.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/x_init.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/x_math.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/x_memory_heap.cpp", extra_cflags=["-mps-float"]),


            Object(Matching, "game/small_block.cpp"),
            Object(Matching, "game/TextIterator.cpp", extra_cflags=["-mps-float"], table_units=["game/TextIterator_table.cpp"]),
            Object(Matching, "game/TextIterator_table.cpp", source="game/TextIterator.cpp", is_table=True),
            Object(Matching, "game/VexxTextMessage.cpp", extra_cflags=["-mps-float"], table_units=["game/VexxTextMessage_TextMessageHandler_table.cpp", "game/VexxTextMessage_VexxTextMessage_table.cpp"]),
            Object(Matching, "game/VexxTextMessage_TextMessageHandler_table.cpp", source="game/VexxTextMessage.cpp", is_table=True),
            Object(Matching, "game/VexxTextMessage_VexxTextMessage_table.cpp", source="game/VexxTextMessage.cpp", is_table=True),
        Object(Matching, "game/HealthMeter.cpp", extra_cflags=["-mps-float"], table_units=["game/HealthMeter_table.cpp"]),
        Object(Matching, "game/HealthMeter_table.cpp", source="game/HealthMeter.cpp", is_table=True),
        Object(Matching, "game/InventoryCounters.cpp", extra_cflags=["-mps-float"], table_units=["game/InventoryCounters_InventoryCounter_table.cpp", "game/InventoryCounters_ShardCounter_table.cpp", "game/InventoryCounters_FragmentCounter_table.cpp", "game/InventoryCounters_HeartCounter_table.cpp"]),
        Object(Matching, "game/InventoryCounters_InventoryCounter_table.cpp", source="game/InventoryCounters.cpp", is_table=True),
        Object(Matching, "game/InventoryCounters_ShardCounter_table.cpp", source="game/InventoryCounters.cpp", is_table=True),
        Object(Matching, "game/InventoryCounters_FragmentCounter_table.cpp", source="game/InventoryCounters.cpp", is_table=True),
        Object(Matching, "game/InventoryCounters_HeartCounter_table.cpp", source="game/InventoryCounters.cpp", is_table=True),
        Object(Matching, "game/LetterBoxBars.cpp", extra_cflags=["-mps-float"], table_units=["game/LetterBoxBars_table.cpp"]),
        Object(Matching, "game/LetterBoxBars_table.cpp", source="game/LetterBoxBars.cpp", is_table=True),
        Object(Matching, "game/LoadingScreen.cpp", extra_cflags=["-mps-float"], table_units=["game/LoadingScreen_table.cpp"]),
        Object(Matching, "game/LoadingScreen_table.cpp", source="game/LoadingScreen.cpp", is_table=True),
        Object(Matching, "game/PowerBar.cpp", extra_cflags=["-mps-float"], table_units=["game/PowerBar_table.cpp"]),
        Object(Matching, "game/PowerBar_table.cpp", source="game/PowerBar.cpp", is_table=True),
        Object(Matching, "game/ScreenSlash.cpp", extra_cflags=["-mps-float"], table_units=["game/ScreenSlash_table.cpp"]),
        Object(Matching, "game/ScreenSlash_table.cpp", source="game/ScreenSlash.cpp", is_table=True),
        Object(Matching, "game/AccentLight.cpp", extra_cflags=["-mps-float"], table_units=["game/AccentLight_table.cpp"]),
        Object(Matching, "game/AccentLight_table.cpp", source="game/AccentLight.cpp", is_table=True),
        Object(Matching, "game/cgamecause_createcause.cpp"),
        Object(Matching, "game/GameCauses.cpp", extra_cflags=["-mps-float"], table_units=["game/GameCauses_HitByVexxCause_table.cpp", "game/GameCauses_HitByCreatureCause_table.cpp", "game/GameCauses_VexxCountdownLinkCause_table.cpp", "game/GameCauses_VexxMessageStateChangedCause_table.cpp", "game/GameCauses_VexxKilledCreature_table.cpp"]),
        Object(Matching, "game/GameCauses_HitByVexxCause_table.cpp", source="game/GameCauses.cpp", is_table=True),
        Object(Matching, "game/GameCauses_HitByCreatureCause_table.cpp", source="game/GameCauses.cpp", is_table=True),
        Object(Matching, "game/GameCauses_VexxCountdownLinkCause_table.cpp", source="game/GameCauses.cpp", is_table=True),
        Object(Matching, "game/GameCauses_VexxMessageStateChangedCause_table.cpp", source="game/GameCauses.cpp", is_table=True),
        Object(Matching, "game/GameCauses_VexxKilledCreature_table.cpp", source="game/GameCauses.cpp", is_table=True),
        Object(Matching, "game/cgameconditional_createlinkconditional.cpp"),
        Object(Matching, "game/GameConditionals.cpp", extra_cflags=["-mps-float"], table_units=["game/GameConditionals_table.cpp"]),
        Object(Matching, "game/GameConditionals_table.cpp", source="game/GameConditionals.cpp", is_table=True),
        Object(Matching, "game/cgameevent_createlinkevent.cpp"),
        Object(Matching, "game/GameEvents.cpp", extra_cflags=["-mps-float"], table_units=["game/GameEvents_VexxLevelEvent_table.cpp", "game/GameEvents_CommandLinkEvent_table.cpp", "game/GameEvents_LinkEventToCheckSavedHearts_table.cpp", "game/GameEvents_SpawnOnLevelReloadLinkEvent_table.cpp", "game/GameEvents_LinkEventXBOXDashboard_table.cpp", "game/GameEvents_HudLinkEvent_table.cpp", "game/GameEvents_RespawnGameLinkEvent_table.cpp", "game/GameEvents_VexxFeaturesLinkEvent_table.cpp", "game/GameEvents_VexxConstraintLinkEvent_table.cpp", "game/GameEvents_VexxCountdownLinkEvent_table.cpp", "game/GameEvents_VexxTimerLinkEvent_table.cpp", "game/GameEvents_SpecialCaseLinkEvent_table.cpp", "game/GameEvents_JinxNotificationLinkEvent_table.cpp", "game/GameEvents_LinkEventToLockoutJinxAirControl_table.cpp", "game/GameEvents_LinkEventToDisplayJinxMessage_table.cpp", "game/GameEvents_LinkEventToApplyJinxImpulse_table.cpp", "game/GameEvents_LinkEventToApplyJinxAttackDamage_table.cpp"]),
        Object(Matching, "game/GameEvents_VexxLevelEvent_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_CommandLinkEvent_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_LinkEventToCheckSavedHearts_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_SpawnOnLevelReloadLinkEvent_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_LinkEventXBOXDashboard_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_HudLinkEvent_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_RespawnGameLinkEvent_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_VexxFeaturesLinkEvent_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_VexxConstraintLinkEvent_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_VexxCountdownLinkEvent_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_VexxTimerLinkEvent_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_SpecialCaseLinkEvent_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_JinxNotificationLinkEvent_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_LinkEventToLockoutJinxAirControl_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_LinkEventToDisplayJinxMessage_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_LinkEventToApplyJinxImpulse_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameEvents_LinkEventToApplyJinxAttackDamage_table.cpp", source="game/GameEvents.cpp", is_table=True),
        Object(Matching, "game/GameMaterial.cpp", table_units=["game/GameMaterial_table.cpp"]),
        Object(Matching, "game/GameMaterial_table.cpp", source="game/GameMaterial.cpp", is_table=True),
        Object(Matching, "game/JinxedNavLink.cpp", table_units=["game/JinxedNavLink_table.cpp"]),
        Object(Matching, "game/JinxedNavLink_table.cpp", source="game/JinxedNavLink.cpp", is_table=True),
        Object(Matching, "game/ShardPickup.cpp", table_units=["game/ShardPickup_table.cpp"]),
        Object(Matching, "game/ShardPickup_table.cpp", source="game/ShardPickup.cpp", is_table=True),
        Object(Matching, "game/PlayerAttack.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/PlayerObject.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD"], table_units=["game/PlayerObject_table.cpp"]),
        Object(Matching, "game/PlayerObject_table.cpp", source="game/PlayerObject.cpp", is_table=True),
        Object(Matching, "game/player_object_constants.cpp"),
        Object(Matching, "game/PlayerParms.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/PlayerProxy.cpp", extra_cflags=["-mps-float"], table_units=["game/PlayerProxy_table.cpp"]),
        Object(Matching, "game/PlayerProxy_table.cpp", source="game/PlayerProxy.cpp", is_table=True),
        Object(Matching, "game/fn_8019a480.cpp"),
        Object(Matching, "game/RecentVictims.cpp"),
        Object(Matching, "game/crecentvictims_clear.cpp"),
        Object(Matching, "game/VexxAI.cpp", extra_cflags=["-mps-float"], table_units=["game/VexxAI_StateMachine_table.cpp", "game/VexxAI_State_table.cpp", "game/VexxAI_BaseVexxAI_table.cpp", "game/VexxAI_VexxCinemaAI_table.cpp", "game/VexxAI_802B4B80_table.cpp", "game/VexxAI_802B4860_table.cpp"]),
        Object(Matching, "game/VexxAI_StateMachine_table.cpp", source="game/VexxAI.cpp", is_table=True),
        Object(Matching, "game/VexxAI_State_table.cpp", source="game/VexxAI.cpp", is_table=True),
        Object(Matching, "game/VexxAI_BaseVexxAI_table.cpp", source="game/VexxAI.cpp", is_table=True),
        Object(Matching, "game/VexxAI_VexxCinemaAI_table.cpp", source="game/VexxAI.cpp", is_table=True),
        Object(Matching, "game/VexxAI_802B4B80_table.cpp", source="game/VexxAI.cpp", is_table=True),
        Object(Matching, "game/VexxAI_802B4860_table.cpp", source="game/VexxAI.cpp", is_table=True),
        Object(Matching, "game/FallAwayGameReferee.cpp", extra_cflags=["-mps-float"], table_units=["game/FallAwayGameReferee_FallAwayGameReferee_table.cpp", "game/FallAwayGameReferee_FallAwayPlatform_table.cpp", "game/FallAwayGameReferee_802B5830_table.cpp"]),
        Object(Matching, "game/FallAwayGameReferee_FallAwayGameReferee_table.cpp", source="game/FallAwayGameReferee.cpp", is_table=True),
        Object(Matching, "game/FallAwayGameReferee_FallAwayPlatform_table.cpp", source="game/FallAwayGameReferee.cpp", is_table=True),
        Object(Matching, "game/FallAwayGameReferee_802B5830_table.cpp", source="game/FallAwayGameReferee.cpp", is_table=True),
        Object(Matching, "game/Referee.cpp", extra_cflags=["-mps-float"], table_units=["game/Referee_MiniGameReferee_table.cpp", "game/Referee_StatePlayRound_table.cpp", "game/Referee_StateEndRound_table.cpp", "game/Referee_StateEndGame_table.cpp"]),
        Object(Matching, "game/Referee_MiniGameReferee_table.cpp", source="game/Referee.cpp", is_table=True),
        Object(Matching, "game/Referee_StatePlayRound_table.cpp", source="game/Referee.cpp", is_table=True),
        Object(Matching, "game/Referee_StateEndRound_table.cpp", source="game/Referee.cpp", is_table=True),
        Object(Matching, "game/Referee_StateEndGame_table.cpp", source="game/Referee.cpp", is_table=True),
        Object(Matching, "game/RingsGameReferee.cpp", extra_cflags=["-mps-float"], table_units=["game/RingsGameReferee_RingsGameReferee_table.cpp", "game/RingsGameReferee_SubtractRingPickup_table.cpp"]),
        Object(Matching, "game/RingsGameReferee_RingsGameReferee_table.cpp", source="game/RingsGameReferee.cpp", is_table=True),
        Object(Matching, "game/RingsGameReferee_SubtractRingPickup_table.cpp", source="game/RingsGameReferee.cpp", is_table=True),
        Object(Matching, "game/particle_formula_table.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/SkyBackdrops.cpp", table_units=["game/SkyBackdrops_table.cpp"]),
        Object(Matching, "game/SkyBackdrops_table.cpp", source="game/SkyBackdrops.cpp", is_table=True),
        Object(Matching, "game/SkyColorSphere.cpp", extra_cflags=["-mps-float"], table_units=["game/SkyColorSphere_table.cpp"]),
        Object(Matching, "game/SkyColorSphere_table.cpp", source="game/SkyColorSphere.cpp", is_table=True),
        Object(Matching, "game/StarField.cpp", table_units=["game/StarField_table.cpp"]),
        Object(Matching, "game/StarField_table.cpp", source="game/StarField.cpp", is_table=True),
        Object(Matching, "game/Sun.cpp", extra_cflags=["-mps-float"], table_units=["game/Sun_table.cpp"]),
        Object(Matching, "game/Sun_table.cpp", source="game/Sun.cpp", is_table=True),
        Object(Matching, "game/JinxedCamera.cpp", extra_cflags=["-mps-float"], table_units=["game/JinxedCamera_table.cpp"]),
        Object(Matching, "game/JinxedCamera_table.cpp", source="game/JinxedCamera.cpp", is_table=True),
        Object(Matching, "game/JinxedCameraParameters.cpp"),
        Object(Matching, "game/MiniGameCameraBehavior.cpp", extra_cflags=["-mps-float"], table_units=["game/MiniGameCameraBehavior_table.cpp"]),
        Object(Matching, "game/MiniGameCameraBehavior_table.cpp", source="game/MiniGameCameraBehavior.cpp", is_table=True),
        Object(Matching, "game/Mummy.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/Mummy_BaseMummy_table.cpp", "game/Mummy_Mummy_table.cpp", "game/Mummy_MummyBall_table.cpp"]),
        Object(Matching, "game/Mummy_BaseMummy_table.cpp", source="game/Mummy.cpp", is_table=True),
        Object(Matching, "game/Mummy_Mummy_table.cpp", source="game/Mummy.cpp", is_table=True),
        Object(Matching, "game/Mummy_MummyBall_table.cpp", source="game/Mummy.cpp", is_table=True),
        Object(Matching, "game/Sumo.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/Sumo_Sumo_table.cpp", "game/Sumo_Sumo1_table.cpp", "game/Sumo_Sumo2_table.cpp"]),
        Object(Matching, "game/Sumo_Sumo_table.cpp", source="game/Sumo.cpp", is_table=True),
        Object(Matching, "game/Sumo_Sumo1_table.cpp", source="game/Sumo.cpp", is_table=True),
        Object(Matching, "game/Sumo_Sumo2_table.cpp", source="game/Sumo.cpp", is_table=True),
        Object(Matching, "game/Yabu.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/Yabu_BaseYabu_table.cpp", "game/Yabu_BaseYabuShadowWraith_table.cpp", "game/Yabu_YabuShadowWraith_table.cpp", "game/Yabu_BaseNormalYabu_table.cpp", "game/Yabu_YabuShadowWraith2_table.cpp", "game/Yabu_YabuSmallFireball_table.cpp", "game/Yabu_NormalYabu1_table.cpp", "game/Yabu_MonsterYabu_table.cpp", "game/Yabu_YabuBigFireball_table.cpp", "game/Yabu_NormalYabu2_table.cpp"]),
        Object(Matching, "game/Yabu_BaseYabu_table.cpp", source="game/Yabu.cpp", is_table=True),
        Object(Matching, "game/Yabu_BaseYabuShadowWraith_table.cpp", source="game/Yabu.cpp", is_table=True),
        Object(Matching, "game/Yabu_YabuShadowWraith_table.cpp", source="game/Yabu.cpp", is_table=True),
        Object(Matching, "game/Yabu_BaseNormalYabu_table.cpp", source="game/Yabu.cpp", is_table=True),
        Object(Matching, "game/Yabu_YabuShadowWraith2_table.cpp", source="game/Yabu.cpp", is_table=True),
        Object(Matching, "game/Yabu_YabuSmallFireball_table.cpp", source="game/Yabu.cpp", is_table=True),
        Object(Matching, "game/Yabu_NormalYabu1_table.cpp", source="game/Yabu.cpp", is_table=True),
        Object(Matching, "game/Yabu_MonsterYabu_table.cpp", source="game/Yabu.cpp", is_table=True),
        Object(Matching, "game/Yabu_YabuBigFireball_table.cpp", source="game/Yabu.cpp", is_table=True),
        Object(Matching, "game/Yabu_NormalYabu2_table.cpp", source="game/Yabu.cpp", is_table=True),
        Object(Matching, "game/BlastBug.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/BlastBug_table.cpp"]),
        Object(Matching, "game/BlastBug_table.cpp", source="game/BlastBug.cpp", is_table=True),
        Object(Matching, "game/BoulderDasher.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/BoulderDasher_table.cpp"]),
        Object(Matching, "game/BoulderDasher_table.cpp", source="game/BoulderDasher.cpp", is_table=True),
        Object(Matching, "game/Creature.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD"], table_units=["game/Creature_table.cpp", "game/Creature_SimpleCreature_table.cpp", "game/Creature_BossCreature_table.cpp"]),
        Object(Matching, "game/Creature_table.cpp", source="game/Creature.cpp", is_table=True),
        Object(Matching, "game/Creature_SimpleCreature_table.cpp", source="game/Creature.cpp", is_table=True),
        Object(Matching, "game/Creature_BossCreature_table.cpp", source="game/Creature.cpp", is_table=True),
        Object(Matching, "game/CreatureAnimationOverlays.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/Flemblossom.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/Flemblossom_Flemblossom1_table.cpp", "game/Flemblossom_Flemblossom2_table.cpp"]),
        Object(Matching, "game/Flemblossom_Flemblossom1_table.cpp", source="game/Flemblossom.cpp", is_table=True),
        Object(Matching, "game/Flemblossom_Flemblossom2_table.cpp", source="game/Flemblossom.cpp", is_table=True),
        Object(Matching, "game/Flopper.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/Flopper_table.cpp"]),
        Object(Matching, "game/Flopper_table.cpp", source="game/Flopper.cpp", is_table=True),
        Object(Matching, "game/Flymbee.cpp", extra_cflags=["-mps-float"], table_units=["game/Flymbee_Flymbee_table.cpp", "game/Flymbee_Flink_table.cpp"]),
        Object(Matching, "game/Flymbee_Flymbee_table.cpp", source="game/Flymbee.cpp", is_table=True),
        Object(Matching, "game/Flymbee_Flink_table.cpp", source="game/Flymbee.cpp", is_table=True),
        Object(Matching, "game/GeneralAi.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/GooBeast.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/GooBeast_BaseGooBeast_table.cpp", "game/GooBeast_GooBeast_table.cpp", "game/GooBeast_MiniGooBeast_table.cpp"]),
        Object(Matching, "game/GooBeast_BaseGooBeast_table.cpp", source="game/GooBeast.cpp", is_table=True),
        Object(Matching, "game/GooBeast_GooBeast_table.cpp", source="game/GooBeast.cpp", is_table=True),
        Object(Matching, "game/GooBeast_MiniGooBeast_table.cpp", source="game/GooBeast.cpp", is_table=True),
        Object(Matching, "game/HobbleTrod.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD"], table_units=["game/HobbleTrod_table.cpp"]),
        Object(Matching, "game/HobbleTrod_table.cpp", source="game/HobbleTrod.cpp", is_table=True),
        Object(Matching, "game/Hulk.cpp", extra_cflags=["-mps-float"], table_units=["game/Hulk_table.cpp"]),
        Object(Matching, "game/Hulk_table.cpp", source="game/Hulk.cpp", is_table=True),
        Object(Matching, "game/Krunk.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/Krunk_table.cpp"]),
        Object(Matching, "game/Krunk_table.cpp", source="game/Krunk.cpp", is_table=True),
        Object(Matching, "game/Moddax.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/Moddax_table.cpp"]),
        Object(Matching, "game/Moddax_table.cpp", source="game/Moddax.cpp", is_table=True),
        Object(Matching, "game/Podling.cpp", extra_cflags=["-mps-float", "-finline-functions"], table_units=["game/Podling_table.cpp"]),
        Object(Matching, "game/Podling_table.cpp", source="game/Podling.cpp", is_table=True),
        Object(Matching, "game/Puggle.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/Puggle_table.cpp"]),
        Object(Matching, "game/Puggle_table.cpp", source="game/Puggle.cpp", is_table=True),
        Object(Matching, "game/Rex.cpp", extra_cflags=["-mps-float", "-finline-functions"], table_units=["game/Rex_table.cpp"]),
        Object(Matching, "game/Rex_table.cpp", source="game/Rex.cpp", is_table=True),
        Object(Matching, "game/ShadowCreep.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/ShadowCreep_BaseShadowWraith_table.cpp", "game/ShadowCreep_ShadowWraith_table.cpp", "game/ShadowCreep_ShadowCreep_table.cpp"]),
        Object(Matching, "game/ShadowCreep_BaseShadowWraith_table.cpp", source="game/ShadowCreep.cpp", is_table=True),
        Object(Matching, "game/ShadowCreep_ShadowWraith_table.cpp", source="game/ShadowCreep.cpp", is_table=True),
        Object(Matching, "game/ShadowCreep_ShadowCreep_table.cpp", source="game/ShadowCreep.cpp", is_table=True),
        Object(Matching, "game/ShadowMinion.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD"], table_units=["game/ShadowMinion_table.cpp"]),
        Object(Matching, "game/ShadowMinion_table.cpp", source="game/ShadowMinion.cpp", is_table=True),
        Object(Matching, "game/Shark.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/Shark_table.cpp"]),
        Object(Matching, "game/Shark_table.cpp", source="game/Shark.cpp", is_table=True),
        Object(Matching, "game/Sliph.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/Sliph_table.cpp"]),
        Object(Matching, "game/Sliph_table.cpp", source="game/Sliph.cpp", is_table=True),
        Object(Matching, "game/Snuffle.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/Snuffle_table.cpp"]),
        Object(Matching, "game/Snuffle_table.cpp", source="game/Snuffle.cpp", is_table=True),
        Object(Matching, "game/TikTok.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/TikTok_table.cpp"]),
        Object(Matching, "game/TikTok_table.cpp", source="game/TikTok.cpp", is_table=True),
        Object(Matching, "game/Whisper.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD", "-finline-functions"], table_units=["game/Whisper_Ghost_table.cpp", "game/Whisper_Whisper_table.cpp", "game/Whisper_Snicker_table.cpp"]),
        Object(Matching, "game/Whisper_Ghost_table.cpp", source="game/Whisper.cpp", is_table=True),
        Object(Matching, "game/Whisper_Whisper_table.cpp", source="game/Whisper.cpp", is_table=True),
        Object(Matching, "game/Whisper_Snicker_table.cpp", source="game/Whisper.cpp", is_table=True),
        Object(Matching, "game/YabuGuard.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD"], table_units=["game/YabuGuard_table.cpp"]),
        Object(Matching, "game/YabuGuard_table.cpp", source="game/YabuGuard.cpp", is_table=True),
        Object(Matching, "game/Attachment.cpp", extra_cflags=["-mps-float"], table_units=["game/Attachment_table.cpp"]),
        Object(Matching, "game/Attachment_table.cpp", source="game/Attachment.cpp", is_table=True),
        Object(Matching, "game/Generator.cpp", extra_cflags=["-mps-float"], table_units=["game/Generator_table.cpp"]),
        Object(Matching, "game/Generator_table.cpp", source="game/Generator.cpp", is_table=True),
        Object(Matching, "game/PlayerLineMonitor.cpp", extra_cflags=["-mps-float", "-DMATCHING_BUILD"], table_units=["game/PlayerLineMonitor_table.cpp"]),
        Object(Matching, "game/PlayerLineMonitor_table.cpp", source="game/PlayerLineMonitor.cpp", is_table=True),
        Object(Matching, "game/PlayerProximityMonitor.cpp", extra_cflags=["-mps-float"], table_units=["game/PlayerProximityMonitor_table.cpp"]),
        Object(Matching, "game/PlayerProximityMonitor_table.cpp", source="game/PlayerProximityMonitor.cpp", is_table=True),
        Object(Matching, "game/CinemaDarby.cpp", extra_cflags=["-mps-float"], table_units=["game/CinemaDarby_table.cpp"]),
        Object(Matching, "game/CinemaDarby_table.cpp", source="game/CinemaDarby.cpp", is_table=True),
        Object(Matching, "game/Tracker.cpp", extra_cflags=["-mps-float"], table_units=["game/Tracker_table.cpp"]),
        Object(Matching, "game/Tracker_table.cpp", source="game/Tracker.cpp", is_table=True),
        Object(Matching, "game/WindShip.cpp", extra_cflags=["-mps-float"], table_units=["game/WindShip_table.cpp"]),
        Object(Matching, "game/WindShip_table.cpp", source="game/WindShip.cpp", is_table=True),
        Object(Matching, "game/DialogBackground.cpp", extra_cflags=["-mps-float"], table_units=["game/DialogBackground_table.cpp"]),
        Object(Matching, "game/DialogBackground_table.cpp", source="game/DialogBackground.cpp", is_table=True),
        Object(Matching, "game/CountdownDisplay.cpp", extra_cflags=["-mps-float"], table_units=["game/CountdownDisplay_table.cpp"]),
        Object(Matching, "game/CountdownDisplay_table.cpp", source="game/CountdownDisplay.cpp", is_table=True),
        Object(Matching, "game/WallClimber.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/ClimberProbe.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/MascotInventory.cpp", extra_cflags=["-mps-float"], table_units=["game/MascotInventory_table.cpp"]),
        Object(Matching, "game/MascotInventory_table.cpp", source="game/MascotInventory.cpp", is_table=True),
        Object(Matching, "game/PlayerClimb.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/FallAwayGameAI.cpp", extra_cflags=["-mps-float"], table_units=["game/FallAwayGameAI_table.cpp"]),
        Object(Matching, "game/FallAwayGameAI_table.cpp", source="game/FallAwayGameAI.cpp", is_table=True),
        Object(Matching, "game/JinxedMiniGameAI.cpp", extra_cflags=["-mps-float"], table_units=["game/JinxedMiniGameAI_table.cpp"]),
        Object(Matching, "game/JinxedMiniGameAI_table.cpp", source="game/JinxedMiniGameAI.cpp", is_table=True),
        Object(Matching, "game/RingsGameAI.cpp", extra_cflags=["-mps-float"], table_units=["game/RingsGameAI_table.cpp"]),
        Object(Matching, "game/RingsGameAI_table.cpp", source="game/RingsGameAI.cpp", is_table=True),
        Object(Matching, "game/MotionBlurFullscreenEffectPS2.cpp", extra_cflags=["-mps-float"], table_units=["game/MotionBlurFullscreenEffectPS2_table.cpp"]),
        Object(Matching, "game/MotionBlurFullscreenEffectPS2_table.cpp", source="game/MotionBlurFullscreenEffectPS2.cpp", is_table=True),
        Object(Matching, "game/PrismEdgedBlurFullscreenEffectPS2.cpp", extra_cflags=["-mps-float"], table_units=["game/PrismEdgedBlurFullscreenEffectPS2_table.cpp"]),
        Object(Matching, "game/PrismEdgedBlurFullscreenEffectPS2_table.cpp", source="game/PrismEdgedBlurFullscreenEffectPS2.cpp", is_table=True),
        Object(Matching, "game/RadialBlurFullscreenEffectPS2.cpp", extra_cflags=["-mps-float"], table_units=["game/RadialBlurFullscreenEffectPS2_table.cpp"]),
        Object(Matching, "game/RadialBlurFullscreenEffectPS2_table.cpp", source="game/RadialBlurFullscreenEffectPS2.cpp", is_table=True),
        Object(NonMatching, "game/shimmer_effect_draw.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/shimmer_effect.cpp", extra_cflags=["-mps-float"], table_units=["game/shimmer_effect_table.cpp"]),
        Object(Matching, "game/shimmer_effect_table.cpp", source="game/shimmer_effect.cpp", is_table=True),
        Object(Matching, "game/snapshot_filter_reset.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/SnapshotEffectPS2.cpp", extra_cflags=["-mps-float"], table_units=["game/SnapshotEffectPS2_table.cpp"]),
        Object(Matching, "game/SnapshotEffectPS2_table.cpp", source="game/SnapshotEffectPS2.cpp", is_table=True),
        Object(Matching, "game/suck_hole_effect.cpp", extra_cflags=["-mps-float"], table_units=["game/suck_hole_effect_table.cpp"]),
        Object(Matching, "game/suck_hole_effect_table.cpp", source="game/suck_hole_effect.cpp", is_table=True),
        Object(Matching, "game/water_warp.cpp", extra_cflags=["-mps-float"], table_units=["game/water_warp_table.cpp"]),
        Object(Matching, "game/water_warp_table.cpp", source="game/water_warp.cpp", is_table=True),
        Object(Matching, "game/frame_store.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/portal_renderer.cpp", extra_cflags=["-mps-float"], table_units=["game/portal_renderer_table.cpp"]),
        Object(Matching, "game/portal_renderer_table.cpp", source="game/portal_renderer.cpp", is_table=True),
        Object(Matching, "game/MeshLoader.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/quad_renderer.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/static_mesh_resource.cpp", extra_cflags=["-mps-float"], table_units=["game/static_mesh_resource_table.cpp"]),
        Object(Matching, "game/static_mesh_resource_table.cpp", source="game/static_mesh_resource.cpp", is_table=True),
        Object(Matching, "game/SwooshRender.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/WaterMeshResource.cpp", extra_cflags=["-mps-float"], table_units=["game/WaterMeshResource_table.cpp"]),
        Object(Matching, "game/WaterMeshResource_table.cpp", source="game/WaterMeshResource.cpp", is_table=True),
        Object(Matching, "game/platform_messages.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/render_stage.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/GC_MaterialManager.cpp", extra_cflags=["-mps-float"], table_units=["game/GC_MaterialManager_table.cpp"]),
        Object(Matching, "game/GC_MaterialManager_table.cpp", source="game/GC_MaterialManager.cpp", is_table=True),
        Object(Matching, "game/GC_ShadowManager.cpp", extra_cflags=["-mps-float"], table_units=["game/GC_ShadowManager_table.cpp"]),
        Object(Matching, "game/GC_ShadowManager_table.cpp", source="game/GC_ShadowManager.cpp", is_table=True),
        Object(Matching, "game/System.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/DynamicMesh.cpp", extra_cflags=["-mps-float"], table_units=["game/DynamicMesh_table.cpp"]),
        Object(Matching, "game/DynamicMesh_table.cpp", source="game/DynamicMesh.cpp", is_table=True),
        Object(Matching, "game/ps2_fog_manager.cpp", extra_cflags=["-mps-float"], table_units=["game/ps2_fog_manager_table.cpp"]),
        Object(Matching, "game/ps2_fog_manager_table.cpp", source="game/ps2_fog_manager.cpp", is_table=True),
        Object(Matching, "game/MorphTargets.cpp", extra_cflags=["-mps-float"], table_units=["game/MorphTargets_table.cpp"]),
        Object(Matching, "game/MorphTargets_table.cpp", source="game/MorphTargets.cpp", is_table=True),
        Object(Matching, "game/ps2_alpha_manager.cpp", extra_cflags=["-mps-float"], table_units=["game/ps2_alpha_manager_table.cpp"]),
        Object(Matching, "game/ps2_alpha_manager_table.cpp", source="game/ps2_alpha_manager.cpp", is_table=True),
        Object(Matching, "game/ps2_streaming_video.cpp", extra_cflags=["-mps-float"], table_units=["game/ps2_streaming_video_table.cpp"]),
        Object(Matching, "game/ps2_streaming_video_table.cpp", source="game/ps2_streaming_video.cpp", is_table=True),
        Object(Matching, "game/thp_player.cpp", extra_cflags=["-mps-float"]),
        Object(Matching, "game/thp_draw.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/MemoryBucket.cpp"),
            Object(Matching, "game/BlockPool.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Blending.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/TransformBox.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/Backdrop.cpp", extra_cflags=["-mps-float"], table_units=["game/Backdrop_table.cpp"]),
            Object(Matching, "game/Backdrop_table.cpp", source="game/Backdrop.cpp", is_table=True),
            Object(Matching, "game/HUD.cpp", extra_cflags=["-mps-float"], table_units=["game/HUD_table.cpp"]),
            Object(Matching, "game/HUD_table.cpp", source="game/HUD.cpp", is_table=True),
            Object(Matching, "game/DynamicMeshBase.cpp", extra_cflags=["-mps-float"], table_units=["game/DynamicMeshBase_table.cpp"]),
            Object(Matching, "game/DynamicMeshBase_table.cpp", source="game/DynamicMeshBase.cpp", is_table=True),
            Object(Matching, "game/SimpleAnimations.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/StaticMeshBase.cpp", extra_cflags=["-mps-float"], table_units=["game/StaticMeshBase_table.cpp"]),
            Object(Matching, "game/StaticMeshBase_table.cpp", source="game/StaticMeshBase.cpp", is_table=True),
            Object(Matching, "game/WaterMeshBaseResource.cpp", extra_cflags=["-mps-float"], table_units=["game/WaterMeshBaseResource_table.cpp"]),
            Object(Matching, "game/WaterMeshBaseResource_table.cpp", source="game/WaterMeshBaseResource.cpp", is_table=True),
            Object(Matching, "game/InterestManager.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/FreeFollowCameraBehavior.cpp", extra_cflags=["-mps-float"], table_units=["game/FreeFollowCameraBehavior_table.cpp"]),
            Object(Matching, "game/FreeFollowCameraBehavior_table.cpp", source="game/FreeFollowCameraBehavior.cpp", is_table=True),
            Object(Matching, "game/TerrainAvoidanceCone.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/SpaceProbe.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/ShadowLight.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/ShadowManager.cpp", extra_cflags=["-mps-float"], table_units=["game/ShadowManager_table.cpp"]),
            Object(Matching, "game/ShadowManager_table.cpp", source="game/ShadowManager.cpp", is_table=True),
            Object(Matching, "game/ShimmerEffect.cpp", extra_cflags=["-mps-float"], table_units=["game/ShimmerEffect_table.cpp"]),
            Object(Matching, "game/ShimmerEffect_table.cpp", source="game/ShimmerEffect.cpp", is_table=True),
            Object(Matching, "game/SnapshotEffect.cpp", extra_cflags=["-mps-float"], table_units=["game/SnapshotEffect_table.cpp"]),
            Object(Matching, "game/SnapshotEffect_table.cpp", source="game/SnapshotEffect.cpp", is_table=True),
            Object(Matching, "game/CollisionTestTask.cpp", extra_cflags=["-mps-float"]),
            Object(Matching, "game/SimpleTask.cpp"),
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
            Object(Matching, "game/minigame_container_copies.cpp", extra_cflags=["-mps-float"], table_units=["game/minigame_container_copies_TakeAwayUserControlAI_table.cpp", "game/minigame_container_copies_table.cpp"]),
            Object(Matching, "game/minigame_container_copies_TakeAwayUserControlAI_table.cpp", source="game/minigame_container_copies.cpp", is_table=True),
            Object(Matching, "game/minigame_container_copies_table.cpp", source="game/minigame_container_copies.cpp", is_table=True),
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
