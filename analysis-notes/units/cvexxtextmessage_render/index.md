---
unit: game/cvexxtextmessage_render
symbol: CVexxTextMessage::Render
status: matched
score: 409/409
updated: 2026-12-23
levers: [mps-float, float-literals-own-rodata, inline-return-local, gcse-operand-order, loop-insn-count, asm-label-on-definition]
---

# CVexxTextMessage::Render

## Summary

Draws one text message: the characters already shown, the button icons in the text, and the blinking "press a button"
icon. PS2: `Render__16CVexxTextMessageFv` (0x0019EB60). Matched by `verify_unit.py`; the DOL gate is pending.

## Attempts

- 2026-12-23: rewritten from the retail disassembly and the PS2 version. `verify_unit.py --all` → `409/409` (was size
  1552/1636). `.rodata` 0x8027DEC0-0x8027DEF8 is now owned by the unit and equals retail (0x38 bytes). Measured steps:
  - Real types, `IsTimed()` as in `fn_801a18cc`, literals: 1592 bytes. The old draft had the size test the wrong way round.
  - `if (original) text[0] = c; else text[0] = normal;` in place of a conditional expression: 1628.
  - `CharacterWidth` with one local and one `return`, not two returns: 1632 (retail's `fmr f31,f0`).
  - Same operand order for both `scale * width`, viewport size inside the call arguments, `-mps-float`: 368/409, full size.
  - `scale` declared before `font`, a vector `operator[]` that returns a reference (`lwzx r3,r11,r9`), and the icon width
    0x42199999: 409/409.

## New levers

| Symptom | Mechanism | Lever |
|---|---|---|
| Retail keeps an `fmr` copy of a product before a test; ours has none | `gcse` treats `a * b` and `b * a` as different expressions | Same operand order in both places (`scale * width`): the copy appears |
| A two-use `lis` moves out of the loop and takes an extra saved register | Second loop pass moved `lbl_80320850` at 283 real insns, not at 285 (`-dL`) | Write one-use values (`right - left`) in the call arguments, not in locals. This also put the `subf` after the second call as in retail |
| No object, no message, exit code 0 | An `__asm__` label on a method that is **defined** gives `.L_f*<name>_s:`, which stops the SN assembler | Label declarations only; rename the definition in `tools/sym_fixups.json` |
| A destructor with an `__asm__` label is never called | Seen in the `-S` output; cause not studied | Declare `~view();` and map `_._4view` in `tools/sym_fixups.json` |

## Open points

- The coordinator must run the DOL gate for the promotion.
- `38.399998f` is the exact retail value (0x42199999). `38.4f` gives 0x4219999A, but `28.8f / 0.75f` and `480 * 0.08f` give
  the retail value, so the original was probably an expression. Which one is unknown.
- Field and global names are ours, apart from method names from the PS2 build.
