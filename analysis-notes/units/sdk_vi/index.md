---
unit: game/sdk_vi
symbol: sdk_vi
status: matched
score: 16/16
updated: 2026-12-22
levers: []
---

# sdk_vi

## Summary

Video interface (0x80038C7C-0x8003A638). CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` into its own file, rewritten from the disassembly with its own data. Register shadow with a 64-bit mask of changed registers. `fn_80038EA4` is kept out of line with `#pragma dont_inline`. The settling delay in `fn_80038F34` counts in a `volatile` local, which retail stores and reloads on every pass; `lint_fakes.py` reports it (1 blocking) and it is kept on purpose, as it is the real type. Result: matched, 16/16.
