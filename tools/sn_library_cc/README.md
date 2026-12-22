# Library compiler

Builds the `cc1` that SN Systems used for its own prebuilt libraries (libm and libgcc). It is not any ProDG version that is
available: 3.5 to 3.9.3 all fail on the same functions. Evidence:
[`analysis-notes/sessions/2026-12-22-older-library-compiler.md`](../../analysis-notes/sessions/2026-12-22-older-library-compiler.md).

- `build.py`: `ninja` runs it once and puts the result in `build/compilers/ProDG/3.9.3-library/`. It needs SN's GCC source in
  `GC source code/NGC_GNU_SRC/NGC` (or `SN_GCC_SRC`), `make`, and `clang` (macOS) or `gcc` (Linux). It takes a few seconds.
- `patches/1-host.patch`: the port to a modern host. `patches/2-library-build.patch`: the three real changes.
- Only units marked `toolchain_version=library_toolchain` in `configure.py` use it.

**Licence.** The patches change GCC, so they are under the GPL, version 2 or later. The `Makefile`, `host/auto-host.h` and the
ideas in the host patch come from `tools/sn-gcc` of the RE4 decompilation, which is CC0.
