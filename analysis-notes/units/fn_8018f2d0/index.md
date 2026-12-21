---
unit: game/fn_8018f2d0
symbol: fn_8018F2D0
status: matched
score: 165/165
updated: 2026-12-21
levers: [combine, scheduling, register-allocation]
---

# fn_8018F2D0

## Summary

The function copies a transform, then either scales its rows or applies a sine-driven translation along Y in modes 63 and 64. All 660 bytes match with the default ProDG flags.

## Attempts

- 2026-12-17 — [163/165](2026-12-17-near-match.md). Three separate pointers kept the component loads alive until register allocation. All registers matched, but the load of M[1][2] issued before the multiply at +0x1EC.
- 2026-12-18 — [163/165](2026-12-18-untested-ideas.md). Reusing the M[1][0] temporary for M[1][3] fixed instruction order but tied both loads to f8.
- 2026-12-21 — **165/165**. End the inner single-pass loop after loading Y. Compute the Y product immediately, then reuse its input for the X product. The second assignment folds into the sum and disappears before register allocation.

## Why the second assignment matters

```cpp
float y0 = column0 * y;
float x = w[-2];
column0 = out->M[0][0] * x;
float xy0 = column0 + y0;
```

In the ProDG flow dump, instruction 419 reads pseudo 173 for the Y product. Instruction 428 writes the X product back to 173. The add at 431 lists 419 first, but moving that multiply into the add would cross the new definition of 173. Combine leaves 419 alone and folds 428 into 431. This removes the second definition of 173 before allocation, so the first load and multiply can both use f10. The loop boundary keeps the multiply ahead of the M[1][2] load.

The three component pointers refer into one float array. The X reload affects allocation, then disappears because f13 already holds the stored value.

## Verification

The Ninja object passed relocation-aware verification at 165/165 with zero assembly instructions. The linked DOL SHA-1 is `8b48e23a123a4a5509f5ee924bda11bfc780b76e`.
