---
unit: game/sdk_db
symbol: fn_8002092C
status: matched
score: 5/5
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_db

## Summary

Dolphin SDK, debugger interface: 0x8002092C - 0x80020A18. One original file, split from the graphics suite.

## Attempts

- 2026-12-22: `verify_unit.py` → 4/5. 4/5. `fn_8002099C` is hand-written assembly in retail (`mfmsr`, `ori`, `mtmsr`, branch to `fn_80020954`), so the unit stays open under the no-asm rule. The saved context pointer is read through a named `u32*` local at physical address 0xC0.
- 2026-12-22 (assembly exception): 5/5. The hand-written functions are now `asm` functions, listed in `docs/asm-exceptions.md`.
- 2026-12-26: owns `.bss` 0x80301140-0x80302140 and `.sdata` 0x8031FE70-0x8031FE78: `DBStack` (4096 bytes) and `DBStackEnd`, which points 8 bytes before its end. 0x80302138 is that place, not an object of its own. Nothing reads them. `main.dol` OK.
