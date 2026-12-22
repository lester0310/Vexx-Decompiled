---
unit: game/compiled_text_parser_position
symbol: CCompiledTextFileParser::GetNext
status: matched
score: 5/5
updated: 2026-12-22
levers: []
---

# Compiled text parser position

## Summary

The parser tail at 0x800B9FA0–0x800BA00C precedes actor math. GetNext forwards the output and offset to fn_8012E4C8. Save and restore use the slot at +0x40. The two zero returns have provisional signatures.

## Attempts

- 2026-12-22: Stock ProDG, two symbol renames for the parser methods. verify_unit.py --all 5/5 (27 instructions), asmcheck 0, main.dol SHA-1 OK. Report and dashboard regenerated.
