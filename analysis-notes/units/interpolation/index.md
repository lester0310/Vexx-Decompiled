---
unit: game/interpolation
symbol: fn_8011750C
status: matched
score: 2/2
updated: 2026-12-22
---

# interpolation

## Summary

Two small helpers (0x8011750C-0x801175EC), split from `collision_spatial_traversal_suite`. Matched. The next constants in retail belong to functions that
the linker removed, so `lbl_8026D7CC` stays external.

## Attempts

- 2026-12-22: matched, 2/2 (DOL SHA-1 OK), with `-mps-float`. `to -= from; to = to * k + from;` keeps the order of the `fmadds`.
