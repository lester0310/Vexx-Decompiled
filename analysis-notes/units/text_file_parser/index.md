---
unit: text_file_parser
status: matched
score: 87/87
updated: 2026-12-24
---

# text_file_parser

`CTextFileParser`, `CPlainTextFileParser` and the start of `CCompiledTextFileParser` (0x800B69FC-0x800B9768). The rest of the original file is `compiled_text_file_parser`.
Class declarations are shared in `src/game/text_file_parser.hpp`. Method names and argument types come from the PS2 release, in the order of the method tables 0x802AAAA0 (compiled), 0x802AAC90 (plain) and 0x802AAE80 (base).
Strings and method tables stay outside the unit. Names of enumeration values and of `Following`, `Save` and `Restore` are guesses.

## Attempts

- 2026-12-24: 87/87. First draft 79/87. `GetProperty`: the flag cases need a pointer, a copy of the mask, and one assignment `*flags = on ? *flags | mask : *flags & ~mask` (`if`/`else` with `|=` and `&=` leaves 36 to 62 instructions different).
  `FileName` differs per class: a result variable set in `if`/`else` (plain) and two returns (compiled). `GetBoolean` sets the result before the value.
