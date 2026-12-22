---
unit: game/actor_hierarchy_behavior_suite
symbol: fn_800BA00C
status: pending
score: 0/134
updated: 2026-12-22
levers: []
---

# Actor hierarchy and base behavior

## Summary

After the parser split, actor code begins at 0x800BA00C. Unnamed leaf functions have provisional types. The register usage alone cannot distinguish pointers from integers or establish unused arguments.

## Attempts

- 2026-12-22: Recovered GetNext, saved position at +0x40, ForceRefresh, GroundInfoIsActive and other leaf functions. Stock build and verify_unit.py --all gave 33/355 exact (previously 14/355). All 19 edits matched. asmcheck found zero instructions. Next unresolved function is fn_800BA00C.
- 2026-12-22: Moved the five exact parser functions to compiled_text_parser_position. The remaining suite has 28/350 exact.
- 2026-12-22: Split at 0x800D221C, 0x800D24CC, 0x800D3868 and 0x800D3B0C. Component access 18/18 and world motion 17/17 promoted. Earlier range remains 0/134. History/orientation and collision/placement are separate pending units.
