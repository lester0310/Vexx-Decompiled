# 2026-12-21: part of the "game" code is CodeWarrior SDK code

## Finding

`platform_game_main_loop_suite` from 0x80030B14 to 0x8003A638 is the Dolphin SDK (OS, SI, PAD, VI), and it was
compiled with Metrowerks CodeWarrior, not ProDG. No C++ source can match it with ProDG 3.9.3.

- Prologue test: CodeWarrior saves LR with `stw r0,4(r1)` before `stwu`; ProDG saves it after. All 111 functions with a
  frame in that range use the CodeWarrior order, none use the ProDG order. From 0x8003A654 on, all are ProDG.
- None of the 111 has ever matched. All frame-using matches in the suite are after 0x8003A654.
- Direct proof: the unmodified reference sources in `tools/ref/dolsdk2001` and `tools/ref/re4/src/lib`, compiled with
  CodeWarrior **GC/1.2.5n** (`-O4,p -proc gekko -fp hard -enum int -Cpp_exceptions off -char signed -inline auto`),
  reproduce 123 functions of this suite byte for byte (relocation fields masked, functions of 4+ instructions). With the
  41 already matched that would cover 162 of the 233 functions before the split. 22 of the 123 are whole-function `asm`
  in the SDK source (cache, context and interrupt primitives).

This was tested in scratch only. The build still uses ProDG alone, as AGENTS.md requires. Adding a second compiler is
the owner's decision.

## Other pending units with CodeWarrior code (same prologue test)

| Unit | CodeWarrior functions with a frame | Bytes in them |
|---|---|---|
| `platform_gx_pipeline_hal_suite` | 193 | 58,656 |
| `platform_audio_hardware_driver_suite` | 54 | 15,012 |
| `audio_driver_spu_hal_suite` | 33 | 16,440 |

`particle_effects_simulation` (7), `x_strings` (12), `platform_boot_hardware_init_suite` (3) and
`post_processing_effects` (1) also hit the test but were not looked at.

## The ProDG vendor part (0x8003A654-0x8003F964)

libgcc division and the float fdlibm kernels did not match with ProDG 3.5, 3.7, 3.8.1 or 3.9.3 and five flag sets, using
the RE4 sources and RE4's `-msafe-sda -G 1024 -fno-builtin -mstrict-align`. Best similarity: `kf_rem_pio2` 70%.

`fn_8003A850`: one `digit` variable shared by both digit loops, and real literals (0.0, 1.0, 10.0, 2^-54, 0.5), raise
instruction similarity from 77.8% to 80.6%. The repo source is unchanged.

## fn_8003F964 promoted

`verify_unit.py` reports a literal as a relocation mismatch until the unit owns that `.rodata`, so 80/89 with literals
was in fact identical code. It is now `game/splash_screen` (89/89, `.rodata` 0x80259298-0x802592A4).
