---
unit: game/fn_80227A94
symbol: fn_80227A94
status: open
score: 2/3
updated: 2026-12-21
levers: []
---

# fn_80227A94

## Summary

Range insert of strings (916/920 bytes) plus two exact neighbours. Split from `resource_pak_manager`.

## Attempts

- 2026-12-21: the same `insertRange` template is exact for `int`. For strings, retail keeps the `tail == 0` condition in cr4 and ours saves it in a general register. 25 forms of the string item (declared or inline constructor, assignment, destructor, field type) do not change it.
