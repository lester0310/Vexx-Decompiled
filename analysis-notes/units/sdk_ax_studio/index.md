---
unit: game/sdk_ax_studio
symbol: fn_80018CE0
status: matched
score: 5/5
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_ax_studio

## Summary

Dolphin SDK, audio mixer channel fades: 0x80018CE0 - 0x800191A8. One original file, split from `platform_audio_hardware_driver_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 5/5, promoted. Lever: assign inside the condition (`if ((step = residue / 160) != 0)`); a separate statement changes where the array address is loaded.
