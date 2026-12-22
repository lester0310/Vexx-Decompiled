---
unit: game/sdk_ax
symbol: _InitSys
status: matched
score: 1/1
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_ax

## Summary

Dolphin SDK, audio mixer shutdown: 0x80017560 - 0x80017594. One original file, split from `platform_audio_hardware_driver_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 1/1, promoted. Exact on the first form. The symbol name `_InitSys` is historical: the function calls the shutdown function of every mixer file.
