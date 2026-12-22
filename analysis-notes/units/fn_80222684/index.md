---
unit: game/fn_80222684
symbol: fn_80222684
status: open
score: 80/93
updated: 2026-12-21
levers: []
---

# fn_80222684

## Summary

`x_std::vector::reserve` for a 16-byte item that starts with a linked weak pointer. Split from `stl_containers_debug_tail`.

## Attempts

- 2026-12-21: only the registers of the old first and new last pointers are swapped (r27/r28). 154 combinations of link, unlink, constructor and record shapes do not change it. Two extra instructions in the destroy loop (`target = 0`) swap them, but retail has no such store.
