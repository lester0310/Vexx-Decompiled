---
unit: iff
status: matched
score: 30/30
updated: 2026-12-24
---

# iff

`Iff` (0x800B3150-0x800B4184), the reader of nested forms and chunks, with its strings (0x80266FF8-0x80267218). Method names and argument types come from the PS2 release; field names, `IffNode` and `readS8` are guesses.
`stringToU32`, `pushCurrentNode` and `exitForm` are in another file (0x8023D8F0).

## Attempts

- 2026-12-24: 30/30. The strings follow the PS2 order of the methods while the code has the small ones at the end, so those are `inline` with `#pragma implementation`; `IffNode` stands before the pragma, or its constructor is emitted too.
  `seekForm`, `seekFirstForm`, `seekNextForm`: `if (i >= 0) do ... while` instead of `while` (13 to 20 instructions). `seekForm`: `wrapped` is set before the call of `stringToU32`; the call then puts it in a saved register (14 instructions).
  The seek after a found chunk is written out in three functions: in a helper above them its message comes first in `.rodata`.
- 2026-12-26: the file owns more of its data: .rodata 0x80266FF8-0x8026725C (was 0x80266FF8-0x80267218). `verify_unit.py` -> 30/30 functions, `main.dol` identical.
