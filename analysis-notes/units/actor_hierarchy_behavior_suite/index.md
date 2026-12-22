---
unit: game/actor_hierarchy_behavior_suite
symbol: CCompiledTextFileParser::GetNext
status: pending
score: 28/350
updated: 2026-12-22
levers: []
---

# Actor hierarchy and base behavior

## Summary

After the parser split, actor code begins at 0x800BA00C. Unnamed leaf functions have provisional types. The register usage alone cannot distinguish pointers from integers or establish unused arguments.

## Attempts

- 2026-12-22: Recovered GetNext, saved position at +0x40, ForceRefresh, GroundInfoIsActive and other leaf functions. Stock build and verify_unit.py --all gave 33/355 exact (previously 14/355). All 19 edits matched. asmcheck found zero instructions. Next unresolved function is fn_800BA00C.
- 2026-12-22: Moved the five exact parser functions to compiled_text_parser_position. The remaining suite has 28/350 exact.
