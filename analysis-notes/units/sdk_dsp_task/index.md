---
unit: game/sdk_dsp_task
symbol: fn_80020D44
status: matched
score: 5/5
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_dsp_task

## Summary

Dolphin SDK, DSP task scheduler: 0x80020D44 - 0x800215C8. One original file, split from the graphics suite.

## Attempts

- 2026-12-22: `verify_unit.py` → 5/5, promoted. The interrupt handler needs the new register value in its own local (`acknowledged`). `lint_fakes.py` reports `volatile u32 mail` in `fn_80021308` (1 blocking): retail stores the mail to the stack and never reads it, which only a `volatile` local gives. Kept on purpose, as in `sdk_vi`. One unused string at 0x802A08E0 belongs to a function the retail linker removed and is not in this unit.
