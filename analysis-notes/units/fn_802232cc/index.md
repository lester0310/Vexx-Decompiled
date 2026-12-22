---
unit: game/fn_802232CC
symbol: fn_802232CC
status: matched
score: 1/1
updated: 2026-12-22
levers: []
---

# fn_802232CC

## Summary

`x_std::list::push_back` for a 32-byte file request that owns its name through an `auto_ptr` (built at 0x8004535C). Split from `stl_containers_debug_tail`.

## Attempts

- 2026-12-21: right instructions once the take is inline; retail clears the source word before it loads the other seven words, ours after. About 520 combinations of copy constructor, member order and list insertion were scored; best 0.712 similarity with equivalent code (0.865 with an implausible member order).
- 2026-12-22: matched 52/52. Two changes were needed: the item is an `auto_ptr` and seven words with the compiler's own copy, and the linking code is written in the
  function with a local `position`, as in `fn_8023AE88`. With the inline `insertBefore`, the scheduler cannot tell the list head from the new item and loads the link after the stores.
