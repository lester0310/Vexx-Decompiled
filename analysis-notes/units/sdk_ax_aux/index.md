---
unit: game/sdk_ax_aux
symbol: fn_80017A5C
status: matched
score: 14/14
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_ax_aux

## Summary

Dolphin SDK, audio mixer auxiliary buses: 0x80017A5C - 0x80017EF0. One original file, split from `platform_audio_hardware_driver_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 14/14, promoted. Lever: each frame counter is raised and wrapped in one pair (`x++; x %= 3;`); raising all of them first changes the register numbers.
