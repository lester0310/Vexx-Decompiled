---
unit: text_file
status: matched-instructions
score: 29/29
updated: 2026-12-24
---

# text_file

`CTextFile` (0x800AFA60-0x800B17C8): words, numbers and formatted values from a text file. Method names and argument types come from the PS2 release; field names are guesses.
Compiled with `-mps-float` (`StrToFloat`: frame 32 bytes larger for 4 saved registers).

## Open

- The constants (0x80266B38-0x80266E78) hold strings of removed print functions ("wt", "at", "%c%s = %d", "%f, "...), so the unit does not own the range; `verify_unit.py` counts functions with constants as different.
- `fn_800B17C8` and `fn_800B17CC` after the class are the empty static initializer of another file.

## Attempts

- 2026-12-24: 28/29 from nothing.
  - All small methods are defined in the class in the order of their addresses; that decides which calls are expanded.
  - `ReadTokenElement`: one `c` and one `i` for the whole function; `IsDelimiter` tests element 0 first.
  - `StrToFloat`: `fraction / divisor` written in both returns, not in a variable.
  - `LoadTextFile`: opening through an inline wrapper moves the store of `external`.
- 2026-12-24 (match/leftovers): `fn_800B0C98` still 6 of 181, 25 more forms (`for (;;)` with `break`, `if` + `do`, flag for `;`, inline tests for `;` or for the others, `switch`, `continue`, nested loops). None gives the test of `;` before the
  jump into the loop test. `mcrf cr6,cr0` in both places means that the result of `c == ';'` is one value that is set before the loop and at its end and read at the loop head. A flag of type `int` or `bool` makes `xori/subfic/adde` instead.
- 2026-12-24 (constants): the unit owns `.rodata` 0x80266B38-0x80266CA0 in `splits.txt`; every word equals retail and `verify_unit.py` gives 28/29.
  The `Get` functions are defined after `ReadTokenElement` (their format strings stand there), the formats of the removed print functions are named constants, and `Delimiters` is a `static const` array,
  which the compiler writes last. `IsDelimiter` needs `while (Delimiters[i])`: with `if (Delimiters[0])` the compiler computes the test. Only `fn_800B0C98` (ZS_GetString, 3 instructions of `cr6`) blocks it.
- 2026-12-24 (PS2-first pass): 29/29. `fn_800B0C98` 6 to 0. The PS2 code has a block after the loop that skips separators: `if (c == ';')` with a loop over line ends and tabs. It is never true there, so retail has no instructions
  for it, but it changes the tests of the loop before it.

The source file was `text_file.cpp` until 2026-12-26; it is `TextFile.cpp` now.
