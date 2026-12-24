---
unit: game/actor_hierarchy_behavior_suite
symbol: fn_800BA00C
status: pending
score: 1/134
updated: 2026-12-24
levers: []
---

# Actor hierarchy and base behavior

## Summary

After the parser split, actor code begins at 0x800BA00C. Unnamed leaf functions have provisional types. The register usage alone cannot distinguish pointers from integers or establish unused arguments.

## Attempts

- 2026-12-22: Recovered GetNext, saved position at +0x40, ForceRefresh, GroundInfoIsActive and other leaf functions. Stock build and verify_unit.py --all gave 33/355 exact (previously 14/355). All 19 edits matched. asmcheck found zero instructions. Next unresolved function is fn_800BA00C.
- 2026-12-22: Moved the five exact parser functions to compiled_text_parser_position. The remaining suite has 28/350 exact.
- 2026-12-22: Split at 0x800D221C, 0x800D24CC, 0x800D3868 and 0x800D3B0C. Component access 18/18 and world motion 17/17 promoted. Earlier range remains 0/134. History/orientation and collision/placement are separate pending units.
- 2026-12-24: fn_800BA160 (vector scale by 1/s, zeroes when s <= K) matched 25/25, asmcheck 0. Guard is `if (s <= K)` with the zero arm first; `if (s > K)` and `!(s <= K)` give a different branch layout. Zero-arm stores must be z, y, x (retail order); the other five orders fail. A temp-free `lbl_80267590` form with z, y, x also matches; the code uses the temp. Constants lbl_8026758C, lbl_80267590, lbl_80267594 are extern const (owned by other units); their values were not read. The `vector3` struct is defined locally, as in fn_8016e194.cpp. Unit score 1/134; the unit stays NonMatching.
