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

**Not done.** Nothing in the build uses the edited compiler. That is a toolchain change and needs the project owner's
approval, like the two CodeWarrior exceptions in `AGENTS.md`.
