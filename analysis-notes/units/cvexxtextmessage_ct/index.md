---
unit: game/cvexxtextmessage_ct
symbol: CVexxTextMessage::__ct
status: matched
score: 111/111
updated: 2026-12-18
levers: [mps-float, typed-struct-layout, non-const-sbss-extern, sched1-reg-dead-order, sym-fixups-reloc]
---

# cvexxtextmessage_ct

## Summary

`CVexxTextMessage::__ct` (444 B, 111 insns). Matches 111/111 with `extra_cflags=["-mps-float"]`
(no stack padding workaround needed) and a `tools/sym_fixups.json` alias for
`CVexxTextMessage::AssignAndFormatText`.

## Attempts

- 2026-12-18 (matched 111/111, promoted): pure ISO C++98, 0 asm:
  1. Fixed constructor signature to `(CVexxTextMessageLayout* self, const char* text, color col, CActor* parent, float maxWidth, int a, int b, int c, int d, float timeout, const color* customCol)` returning `self`, added missing `if (a == 0 && timeout == 0.0f)` check and `f2D8 = a`, and fixed `__nwa__FUiPCci(unsigned int size)` to 1 arg.
  2. Typed `CVexxTextMessageLayout` struct (`MEM_IN_STRUCT_P` + `color` struct assignment for `f2D0`/`f2D4`) fixed `r25`/`r26` allocation and prologue copy order (`mr r26,r7; fmr f30,f2`).
  3. Non-const `extern float lbl_8032084C` (`.sbss`) with `self->f29C = lbl_8027DF90; self->f294 = (int)(lbl_8032084C / lbl_8027DF90);` fixed `lis r10/r9; lfs f0/f12; lwz r11` order.
  4. Reordered stores (`f300/f27C/f2C8/f28C/f288` and `f2AC/f2DC`) for `sched1` `REG_DEAD` tie-breaking.
  5. Enabled `extra_cflags=["-mps-float"]` in `configure.py` (matching sibling `cvexxtextmessage_assignandformattext.cpp`), eliminating `volatile int pad[4]`.
  6. Added `["AssignAndFormatText__16CVexxTextMessageFPCc", "CVexxTextMessage::AssignAndFormatText"]` under `"cvexxtextmessage_ct.o"` in `tools/sym_fixups.json` (left unstaged per pre-existing dirty-file rules).
  7. `verify_unit.py --all` → `OK CVexxTextMessage::__ct 111/111`, `asmcheck.py` → 0 asm.

## Blockers

- None (matched 111/111; `tools/sym_fixups.json` hunk left unstaged for follow-up commit).
