# PlainTextFileParser

- **Source:** `src/game/PlainTextFileParser.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x800B69FC-0x800BA00C, 134 functions; `.rodata` 0x8026742C-0x80267524
- **Status:** Matching, 134/134

## Attempts

- 2026-12-25: joined from `text_file_parser` and `compiled_text_file_parser`. No exception.
  - The strings are declared at the top and defined at the end. Defined at the top, GCC makes second copies in `.rodata` for `GetBoolean` (two) and `OpenStream`.
  - The strings after "rb" show that the original could write such files too; the linker removed those functions.
