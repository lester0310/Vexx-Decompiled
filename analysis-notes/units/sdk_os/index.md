---
unit: game/sdk_os
symbol: fn_80030204
status: matched
score: 14/14
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_os

## Summary

Dolphin SDK, operating system startup and exception vectors: 0x80030204 - 0x80030B14. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: 6/14 functions match. Exact: `fn_80030204`, `fn_8003022C`, `fn_80030354`, `fn_80030748`, `fn_800309F0`, `fn_80030A0C`. `fn_80030390` (OSInit) is 232/238: the six words are the addresses `__ArenaLo` (0x803315A0), `_stack_addr` (0x80331580) and `__ArenaHi` (0x81780000), which the split leaves as numbers because they lie outside every section. `fn_800309C8`, `fn_800309EC`, `fn_80030A20` and `fn_80030ABC` are the exception vectors, assembly in retail, so they need the project owner's approval. The build date and time in the banner are text in the source because the compiler would insert today's. Levers: `#pragma peephole off`; low memory read through a cast, not a fixed-address `extern`, so the loads stay after the stores.
- 2026-12-22 (assembly exception): 13/14. The four vectors match. Open: `fn_80030390` 232/238, because `__ArenaLo`, `_stack_addr` and `__ArenaHi` are addresses that the linker makes.
- 2026-12-22 (assembly exception): 14/14. `fn_80030390` matches: `__ArenaLo`, `_stack_addr` and `__ArenaHi` are made by the linker in retail, so `config/GJXP51/ldscript.ld` now provides their retail addresses.
