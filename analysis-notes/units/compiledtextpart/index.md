# CompiledTextPart

- **Source:** `src/game/CompiledTextPart.cpp`
- **Range:** 0x8012D9A4-0x8012E68C, 18 functions; .rodata 0x80270028-0x80270084
- **Status:** Matching, 18/18

## Attempts

- 2026-12-26: rewritten on the real `CCompiledTextPart` (`compiled_text_part.hpp`), which the text parsers use too. No raw offsets are left; the five `Get` functions for numbers are one macro. `Initialize__23CCompiledTextFileParserFv` (0x8012E274) is really the constructor of `CCompiledTextPart`: a wrong name.
