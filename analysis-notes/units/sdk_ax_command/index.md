---
unit: game/sdk_ax_command
symbol: fn_80017EF0
status: matched
score: 6/6
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_ax_command

## Summary

Dolphin SDK, audio mixer command lists: 0x80017EF0 - 0x80018620. One original file, split from `platform_audio_hardware_driver_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 6/6, promoted. Lever: the frame of `fn_80017F34` is 56 bytes larger than its variables need, which is 14 locals for 14 constant commands: the command macro has its own `u32` local. An inline function does not add them.
