---
unit: game/GC_Input
symbol: fn_80006DD4 (0x80006DD4-0x800084BC)
status: matched
score: 22/22 functions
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
- 2026-12-22: 21/22, constants identical to retail. Levers: the dead zone copies the value first; the range test on the gadget is a `switch`
  with consecutive cases; `fn_80007A64` tests the paused flag first and has a named 0.04f; a named 0.07f declared before `x_GetTime()`;
  0x802580AC-0x802580B8 and 0x802580C0 are constants of functions that the linker dropped.
- 2026-12-22: `fn_80006DD4` (280/288 bytes) is the only open function. Retail has a separate `mulli` for "any other error". Only a dead write in
  a third branch (`else { bit = 0; }`) gives that block (0.9722), and it is not honest source, so it is not in the file. With it, one difference
  stays: in the disconnect message retail has `mr r4,r31` before the `addi r3`. About 46,000 generated forms (index copies, references,
  switch, nested tests, message pointers, loop-level flags) do not give both.
- 2026-12-22: `fn_80006DD4` again, 42 more forms, none exact. The two differences are independent:
  - The extra block: `gcse` puts the `mulli` at the end of the block before the branch unless another block exists at that point. So the
    original had something in "any other error" that a later pass removed. Storing `Error` in each branch does not give it (12 forms).
  - The `mr r4` before `addi r3` in the disconnect message: 30 forms (inline helpers by index, pointer and type, argument order, message
    wrapper, local copies), tested with the dead write as a probe only. None changes it.
- 2026-12-22: the message order in `fn_80006DD4` is solved: `x_printf` returns `int`, not `void` (the DVD unit already had it so). The other callers
  (`GC_Engine`, `GC_Font`, `GC_Video`) stay exact with the `int` prototype, so all four now use it. Only the extra block is open (still 21/22).
  - 360 plain forms with the `int` prototype (`if` chains, `switch`, empty cases, error in a local, reference or pointer) do not give the block.
  - One form is exact: `else if (err == -2)` (or `-3`) that calls an empty inline function with the error as argument. As a probe it passed all
    gates (22/22, DOL SHA-1 OK, lint 0 blocking). A plain `else`, or both values in one test, is not exact. So the original very likely had
    a debug call for one of these two errors that the release build emptied. Its name, text and which error are not in the binary, so the
    source does not have it: it needs the project owner's decision (compare the stand-in rule in `AGENTS.md`).
- 2026-12-22: 22/22, promoted (DOL SHA-1 OK, lint 0 blocking, 0 asm). The project owner accepted the empty debug call as a stand-in:
  `ReportPadError` in `fn_80006DD4`. Its name and the choice of error -2 over -3 are guesses. Replace it if better evidence appears.
- 2026-12-22: recheck of the stand-in: 70 of 72 without it. An unread local that reads the error (four forms) is exact too. It is no better evidence, so the approved stand-in stays.
