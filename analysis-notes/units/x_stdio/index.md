---
unit: x_stdio
status: matched
score: 27/27
updated: 2026-12-24
---

# x_stdio

Console output and file access through replaceable handlers (`x_printf`, `x_SetIOHandlers`, the default handlers, the queue of pending reads).
0x8013A098-0x8013AC50 with its own `.rodata`, `.data` and `.bss`. Contains the former unit `x_SetPrintHandlers`, which is in the middle of this file.

## Attempts

- 2026-12-24: 27/27, promoted. 19/27 on the first draft. Retail emits the small functions between the static initializer and its two stubs. `-finline-functions` gives a wrong order here (it also
  moves `fn_8013A3A4`); `inline` definitions after the pragma pair, as in `GC_Font` and `swoosh`, are right and need no exception. The count of a read needs `if`/`else`, not a default value.
- 2026-12-26: the file owns more of its data: .rodata 0x802722A0-0x802722F0 (was 0x802722E8-0x802722F0). `verify_unit.py` -> 27/27 functions, `main.dol` identical.
