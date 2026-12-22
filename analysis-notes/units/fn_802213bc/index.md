---
unit: game/fn_802213BC
symbol: fn_802213BC
status: matched
score: 1/1
updated: 2026-12-22
levers: []
---

# fn_802213BC

## Summary

4x4 matrix product, returned by value. Split from `stl_containers_debug_tail`. Built with `-mps-float`.

## Attempts

- 2026-12-21: retail is hand-written paired-single assembly (`psq_l`, `ps_madds0`), which the no-asm rule excludes. The source is a plain C++ equivalent. Not matchable under the current rules.
- 2026-12-22: matched 64/64 without assembly. The note above was wrong: this is compiler output (scheduled, `f26`-`f31` saved with `stfd`). The paired-single builtins
  in the same shape as `fn_8018afb4` give every instruction; `mr r9,r3` comes from returning the matrix by value, built by its eight-value constructor.
