# Library code from an older SN compiler (libm, libgcc)

**Finding.** The maths functions (libm, 0x8003C6E0-0x8003E360) and the 64-bit division helpers (libgcc,
0x8003E414-0x8003F964) were not built by the stock ProDG 3.9.3 compiler. The best explanation is that SN shipped them as
prebuilt libraries from another, probably older, build of the same GCC 2.95.3 port.

**Evidence.** SN's published compiler source (`GC source code/`, v1.79) was built in a scratch folder with three edits,
then compared with 3.9.3 on the same C source and the same flags. Differing instructions, call names ignored:

| Retail | Function | Size | Edited compiler | Stock 3.9.3 |
|---|---|---|---|---|
| `fn_8003C6E0` | `fmod` | 227 | 0 | 185 |
| `fn_8003CA6C` | `log10` | 75 | 0 | 33 |
| `fn_8003CB98` | `floor` | 91 | 0 | 46 |
| `fn_8003CD04` | `cosf` | 55 | 0 | 0 |
| `fn_8003CDE0` | `tanf` | 32 | 0 | 0 |
| `fn_8003CE60` | `log` | 164 | 0 | 66 |
| `fn_8003D0F0` | `__kernel_cosf` | 58 | 0 | 34 |
| `fn_8003D1D8` | `__kernel_sinf` | 43 | 0 | 22 |
| `fn_8003D284` | `__kernel_tanf` | 137 | 0 | 94 |
| `fn_8003D4A8` | `__ieee754_rem_pio2f` | 212 | 0 | 26 |
| `fn_8003D7F8` | `fabsf` | 9 | 0 | 0 |
| `fn_8003D81C` | `__kernel_rem_pio2f` | 547 | 0 | 125 |
| `fn_8003E0A8` | `floorf` | 54 | 0 | 11 |
| `fn_8003E180` | `scalbnf` | 71 | 0 | 0 |
| `fn_8003E29C` | `copysignf` | 13 | 0 | 0 |
| `fn_8003E414` | `__divdi3` | 356 | 0 | 241 |
| `fn_8003EA40` | `__moddi3` | 337 | 0 | 228 |
| `fn_8003EF84` | `__udivdi3` | 326 | 0 | 193 |
| `fn_8003F49C` | `__umoddi3` | 306 | 0 | 93 |
| `__floatdidf` | `__floatdidf` | 23 | 0 | 4 |

The same source is exact 20 of 20 with the edited compiler and 5 of 20 with 3.9.3.

Two controls:

- SN's source built the same way without the edits gives the 3.9.3 numbers on all 20 functions, and 0 differences on
  all of `game/crt_format`. So the edits cause the change, not the way the compiler was built.
- The edited compiler gets `game/crt_format` wrong (`x_vsprintf` 280 instructions, `fn_8003A850` 121). So the image
  really holds code from two compilers.

The edits and flags were found by trying variants against some of these functions, so the table is partly a fit. "Older"
is an inference: the edits restore original GCC values that SN later changed. The exact version is not known.

**The three edits** (`rs6000.md`, `rs6000.h`):

1. ppc750 instruction timings back to the original GCC values: compare and delayed compare 3 (was 1), float compare 5
   (was 1), move to CTR/LR 4 (was 3), float arithmetic 3 (was 1), double multiply 4 (was 2).
2. `BRANCH_COST` 3 (was 0).
3. One extra `(use (match_dup 2))` after the `fctiwz` set in the `fix_truncdfsi2` split.

**Flags.** Both as C, not C++. libm: `-O2 -G1024 -msafe-sda -fno-builtin -mstrict-align`, with sizes written on the
tables. libgcc: `-O2 -G1024 -U_ARCH_PPC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -DL_<piece>`.

**What is stock.** SN's formatting code just before it matches with 3.9.3. It is now its own unit, `game/crt_format`.

**Done.** Approved by the project owner and added on 2026-12-22: see "Added to the build" below.

## Second check (another session, same day)

The table above was measured again with separate scripts: 20 of 20 with the edited compiler, 5 of 20 without the edits.

- **No shipped compiler does it.** ProDG 3.5 (V1.37), 3.5b140, 3.7, 3.8.1 and 3.9.3 give the same counts, 5 of 20, with the
  final sources and flags. So do 56 other CPU, tuning and optimiser settings, tried on 3.5 and 3.9.3: never more than 5.
- **The constants match too.** The `.sdata` and `.sdata2` bytes of the maths files are in the DOL in the same order as the
  code, from 0x8031FFF0 and from 0x80320AD8. The four division tables follow at 0x80321014. The edits were not tuned on data.
  Three very small pools (`cosf`, `tanf`, `floorf`) are too short to locate by searching.
- **Edits 1 and 2 undo changes that SN recorded.** The source has `SN-Phil: set cheap branches for NGC` above
  `BRANCH_COST 0`.
- **Edit 3 is the weak one.** It was chosen by trying variants. Only `fn_8003D0F0`, `fn_8003D1D8`, `fn_8003D284`,
  `fn_8003D4A8` and `fn_8003D81C` depend on the form of that pattern.
- **Sources.** SN's own `libgcc2.c` in `GC source code/` gives the five libgcc functions exactly. The maths sources are
  fdlibm, under Sun's permissive notice. RE4's `LICENSE` puts its `tools/` (build script and host patches) under CC0; its
  `src/` is not covered, so the scratch `tconfig.h`, which came from there, must be written again.

**Also found.** 0x80153F60-0x8015402C, inside `jinxed_game_level_suite`, is libgcc's exception code: `__default_terminate`,
`__terminate`, `eh_context_initialize` and `eh_context_static`. All four are exact from SN's `libgcc2.c` with `-G8`, with either
compiler. That is a different `-G` value from the project's, so it also needs approval.

## Added to the build

`tools/sn_library_cc` builds the compiler from `GC source code/` with two patches: the host port, and the three edits above.
Nothing else is changed. The scratch build also had a memory-flag change from the RE4 project (`MEM_SET_IN_STRUCT_P`); it is
not needed. Without it, the host port alone still equals the shipped 3.9.3 `cc1.exe` on the 20 functions, and the three edits
still give 20 of 20.

The old `platform_game_main_loop_suite` is now 25 units, one for each original file: 15 of libm code, one libm constant, 9 of
libgcc. All 25 functions are exact, and the image links to the retail checksum with the constants from source.

- **`sinf` was linked and then dropped.** Four zero bytes at 0x8032003C sit between the constants of `cosf` and `tanf`. No code
  uses them. `sf_sin.c` compiles to exactly one such constant, so `libm_sinf` holds only that.
- **Symbol sizes.** Several `.sdata2` symbols covered more than one file (for example `lbl_80320AE0`) and were split at the
  file boundaries. `lbl_803201B0` needed `align:8`.
