---
unit: game/fn_8015e98c
symbol: fn_8015E98C
status: matched
score: 174/174
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, locals-not-reassigned-parameters, declaration-order]
---

# fn_8015E98C

## Attempts

- 2026-12-21: matched 174/174. Twin of `fn_8015c890` (string drawn right to left with a drop shadow), without the centring.
  - Same source as the twin, except that `end = string + length` is declared straight
    after `x_strlen`. Declaring it later swaps the hoisted loop constants.
  - `lbl_8027585C` in `symbols.txt` covered a float and the string after it; it is now
    two symbols so the `.rodata` split can end at `0x80275860`.
  - `-mps-float`, literals, own `.rodata` `0x80275848..0x80275860`.

## Blockers

- None (resolved 2026-12-21).
