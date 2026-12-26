---
unit: audio_api
status: matched
score: 29/29
updated: 2026-12-24
---

# audio_api

The C interface of the audio library (`AAA_...`), thin calls to the driver. 0x8013B0B8-0x8013B9A8. Names of the `fn_` calls are unknown.

## Attempts

- 2026-12-24: 29/29, promoted.
- 2026-12-26: the file owns more of its data: .rodata 0x802722F8-0x80272380 (was 0x8027232C-0x80272380). `verify_unit.py` -> 29/29 functions, `main.dol` identical.
