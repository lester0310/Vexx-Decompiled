---
unit: game/GC_Input
symbol: fn_80006DD4 (0x80006DD4-0x800084BC)
status: open
score: 8/22 functions
updated: 2026-12-22
levers: [event-field-order, mps-float]
---

# GC_Input

GameCube controllers: polls the pads, queues events, drives the rumble motors.

## Attempts

- 2026-12-22: split from `platform_boot_hardware_init_suite`. Each original file repeats the `x_debug.hpp` strings at the
  start of its constants, which gives the boundaries (see the session note `2026-12-22-span-10-boot-split.md`).
- 2026-12-22: full rewrite from retail with `-mps-float` (`fn_80008018` keeps 28 unused stack bytes). `input_event` now has
  its real fields; `INPUTQ` and `input_manager` still match.
- Instructions exact, but `verify_unit` still fails on a constant's offset, because an earlier function's constants are not
  right yet: `fn_80007D0C`, `fn_80007FC0`, `fn_80008108`, `fn_80008158`, `fn_800081D4`, `fn_80008268`, `fn_80008358`,
  `fn_800083CC`, `fn_80008444`. Retail also has 1.0f at 0x802580B0 and 0x802580B8 that no instruction uses.
- Event helpers: the order of the field assignments decides the registers. Exact orders are in the source.
- Really open: `fn_80006DD4` (280/288 bytes), `fn_80006EF4` (2956/2928), `fn_80007A64` (408/412), `fn_80007F70` (68/80),
  `fn_80008018`.
  - `fn_80007F70`: retail compares the gadget with 0x185 and 0x193 separately; ours folds them into one range test.
  - `fn_80008018`: retail loads the address of 0.07f before the `x_GetTime` call. Try the constant in a local variable.
  - `fn_80007A64`: retail stores the known-zero `RumblePaused` register, ours the zero in `stop`. Try another type for `stop`.
