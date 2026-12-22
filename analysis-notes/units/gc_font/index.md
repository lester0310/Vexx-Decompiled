---
unit: game/GC_Font
symbol: fn_800063A8 (0x800063A8-0x80006DD4)
status: open
score: 0/10 functions
updated: 2026-12-22
levers: []
---

# GC_Font

Debug font: loads the glyph bitmap, sets the GX state, draws and measures strings.

## Attempts

- 2026-12-22: split from `platform_boot_hardware_init_suite`. Each original file repeats the `x_debug.hpp` strings at the
  start of its constants, which gives the boundaries (see the session note `2026-12-22-span-10-boot-split.md`).
- 2026-12-22: read only. The source still has the old empty stubs. Glyphs are 24 bytes (four texture coordinates, then s16
  offset x, offset y, advance, height at 0x10). `fn_80006B2C` holds the static construction and destruction of the bitmap.
