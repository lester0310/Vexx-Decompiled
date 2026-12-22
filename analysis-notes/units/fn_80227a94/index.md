---
unit: game/fn_80227A94
symbol: fn_80227A94
status: matched
score: 3/3
updated: 2026-12-22
levers: []
---

# fn_80227A94

## Summary

Range insert of strings (916/920 bytes) plus two exact neighbours. Split from `resource_pak_manager`.

## Attempts

- 2026-12-21: the same `insertRange` template is exact for `int`. For strings, retail keeps the `tail == 0` condition in cr4 and ours saves it in a general register. 25 forms of the string item (declared or inline constructor, assignment, destructor, field type) do not change it.
- 2026-12-22: matched, `3/3`. PS2 name: `x_std::vector<x_std::string>::insert(unsigned int, unsigned int, const string*)`.
  `insertRange` now follows the PS2 code: `if (count != 0)`, an `allocateNew` member, `extra` and `rest` named first, and
  copy loops over iterator objects. The `cr4` choice was a tie between two equal priorities. The tie depends on the size
  of the gcse hash table (125 buckets, not 127), so on the number of live copies. The `int` copies still match.
