---
unit: game/fn_802232CC
symbol: fn_802232CC
status: open
score: 164/208 bytes
updated: 2026-12-21
levers: []
---

# fn_802232CC

## Summary

`x_std::list::push_back` for a 32-byte item that hands over its first word when copied. Split from `stl_containers_debug_tail`.

## Attempts

- 2026-12-21: right instructions once the take is inline; retail clears the source word before it loads the other seven words, ours after. About 520 combinations of copy constructor, member order and list insertion were scored; best 0.712 similarity with equivalent code (0.865 with an implausible member order).
