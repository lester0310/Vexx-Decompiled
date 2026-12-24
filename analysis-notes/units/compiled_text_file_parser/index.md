---
unit: compiled_text_file_parser
status: matched
score: 47/47
updated: 2026-12-24
---

# compiled_text_file_parser

`CCompiledTextFileParser` (0x800B9768-0x800BA00C) and the last two functions of `CPlainTextFileParser`. Contains the former unit `compiled_text_parser_position`.
The method names come from the PS2 release: its functions have the same order as the method tables at 0x802AAAA0 (compiled) and 0x802AAC90 (plain), 60 entries each.
The original file starts earlier (`text_file_parser`), so the method tables and the empty string stay outside; `#pragma interface` keeps the tables external.

## Attempts

- 2026-12-24: 47/47, promoted. 44/47 on the first draft. `SavePosition` needs a reference to the saved position; `Close` stores data, length, started in this order.
- 2026-12-24: declarations moved to `text_file_parser.hpp`; still 47/47.
