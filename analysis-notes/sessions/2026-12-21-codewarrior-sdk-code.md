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

The owner approved CodeWarrior for SDK units later the same day; see "Toolchain added" below. The reference sources
were used only for this measurement. They are not copied into the repo, because their licenses do not allow it.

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

## Toolchain added

SDK units use `toolchain_version=sdk_toolchain, cflags=cflags_sdk` in `configure.py`. The ProDG linker accepts the
CodeWarrior objects and the DOL SHA-1 is unchanged. Changing one constant in `sdk_os_alloc.cpp` changed exactly one DOL
word, so the gate does see these objects.

The range is now split like this:

| Unit | Range | Compiler | Exact |
|---|---|---|---|
| `sdk_os_alarm` | 0x80030B14-0x8003120C | CodeWarrior | 5/9 |
| `sdk_os_alloc` | 0x8003120C-0x8003151C | CodeWarrior | 6/6, promoted |
| `sdk_os_arena` | 0x8003151C-0x8003153C | CodeWarrior | 4/4, promoted |
| `sdk_os_audio` | 0x8003153C-0x800317D0 | CodeWarrior | 1/2 |
| `platform_dolphin_sdk_suite` | 0x800317D0-0x8003A638 | CodeWarrior | 38/165 |
| `platform_game_main_loop_suite` | 0x8003A638-0x8003F964 | ProDG | 31/46 |

Total: 85 of 232 exact, from 41. One earlier match was lost: `fn_80032254` returns r1, which ProDG reached with
`__builtin_frame_address` and CodeWarrior only with asm. The allocator, arena and audio files are new; the rest is our
earlier source with the levers below.

## CodeWarrior levers

- **Fixed-address registers.** `extern volatile unsigned short REGS[32] : 0xCC005000;` gives the retail base-register
  addressing. A cast pointer gives folded displacements.
- **`-bool off`.** The retail files are C, where a comparison is an `int`. Without the flag, C++ narrows it (`clrlwi`,
  or `rlwinm ...,24,31` in place of `srwi`).
- **Peephole pass.** After an `asm` function CodeWarrior 1.2.5n skips the peephole pass for the rest of the file. Checked
  with one file holding the same C function before and after an `asm` function: the first folds `lwz r0,12324(r3)`, the
  second keeps `addi r3,r3,12288; lwz r0,36(r3)`. Our source cannot contain the `asm` function, so
  `#pragma peephole off` marks those files' ranges. Use it only for SDK files known to hold asm functions.
- **`#pragma auto_inline off`** in `platform_dolphin_sdk_suite`: the unit merges several retail files, and automatic
  inlining would cross their boundaries. Drop it when a file is split out.
- `x >> 16 & 8` and `x & 0x80000` differ: retail pad code shifts first (`rlwinm. r0,r0,16,28,28`).
- `p->a = p->b = 0` stores `b` first.

## Next

Split `platform_dolphin_sdk_suite` along the SDK's own files. `.data`, `.sdata`, `.sbss` and `.bss` are contiguous per
file, so each file can own its data. Files with no asm functions can be promoted whole: font, RTC, thread, pad, serial
interface, sampling rate and video. `sdk_os_audio` lacks one dead `clrlwi r5,r0,16` in `fn_8003153C` (110/111).
