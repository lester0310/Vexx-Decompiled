---
unit: game/fn_801733d8
symbol: fn_801733D8
status: matched
score: 144/144
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, normalize-shared-inv]
---

# fn_801733D8

## Attempts

- 2026-12-21: matched 144/144 (was 127/144 instructions).
  - `Normalize` is the repo's shared inline (see `fn_8018b1a8`): one `inv` variable for both
    branches, and the main branch returns early. Using `if/else` with two `inv` locals
    swaps f11/f12 in the squared-length sum.
  - The direction is copied from the collision normal and then negated in place. A by-value
    `operator-` adds a copy.
  - Single `state` result (`li r30,1`) with the stick test as a bool accessor; the second
    angle test is `<=`.
  - `-mps-float`, literals, own `.rodata` `0x8027A408..0x8027A418`.

## Blockers

- None (resolved 2026-12-21).
