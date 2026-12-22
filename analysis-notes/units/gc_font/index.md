---
unit: game/GC_Font
symbol: fn_800063A8 (0x800063A8-0x80006DD4)
status: matched
score: 10/10 functions
updated: 2026-12-22
levers: [inline-parameter-constants, reassigned-pointer-alias, dropped-function-constants, mps-float]
---

# GC_Font

Debug font: loads the glyph bitmap, sets the GX state, draws and measures strings.

## Attempts

- 2026-12-22: split from `platform_boot_hardware_init_suite`. Each original file repeats the `x_debug.hpp` strings at the
  start of its constants, which gives the boundaries (see the session note `2026-12-22-span-10-boot-split.md`).
- 2026-12-22: read only. The source still has the old empty stubs. Glyphs are 24 bytes (four texture coordinates, then s16
  offset x, offset y, advance, height at 0x10). `fn_80006B2C` holds the static construction and destruction of the bitmap.
- 2026-12-22: **matched, 10/10**, and promoted. Points that were not obvious:
  - Color arguments are a class with a constructor that sets `A` first, passed by value: the caller builds each one in the argument slot.
  - The bitmap setup is an inline helper with every property as a parameter. With literals in the call, the compiler folds `256 * 256 * BPP / 8`.
  - The two characters in the header are read through a byte pointer that is advanced and copied back. The second assignment makes the
    alias analysis lose the pointer's base, so loads and stores stay in source order.
  - 0x80257FB0-0x80257FCC is the constant pool of a function that the linker dropped (same values as `fn_80006798`).
  - 0x80006B80-0x80006D7C are inline functions emitted after the static initializer (pragma pair, as in `performance`).
  - A `::` in an `__asm__` label makes the assembler fail with no message and exit code 0, and the old object stays. Use a safe name and
    `tools/sym_fixups.json`. `symfix.py` now has a `"dtor"` kind for `_GLOBAL_.D.*` stubs.
