---
unit: game/sdk_ax_output
symbol: fn_80018620
status: matched
score: 9/9
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_ax_output

## Summary

Dolphin SDK, audio mixer output and DSP program: 0x80018620 - 0x80018CE0. One original file, split from `platform_audio_hardware_driver_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 9/9, promoted. Levers: the state shared with the interrupts is `volatile`, including the 64-bit time (both halves are loaded although one is used); clear arrays by index, not by pointer; the profile is copied with a loop that counts down.
