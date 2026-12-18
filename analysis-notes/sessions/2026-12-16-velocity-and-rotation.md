# Velocity and rotation matches, December 16, 2026

## fn_80172944 · 147/147 · c02c282

A single-pass loop around the division kept speed in f31 across `x_sqrt`. The explicit `bothZero` test and a const zero symbol gave the expected branch and load order. Compute all three velocity components before storing them.

## fn_8016c970 · 83/83 · 44bc2e3

Use an explicit output pointer for `BuildAngles` and reuse its rotation temporary for the second actor copy. Reading the second vector in y, x, z order and writing z, y, x reproduced the word transfers. With the matching source, adding `const` to the declaration of `lbl_802A7A3C` swapped instructions 15 and 16. The matching declaration makes no assumption about the value changing and the function only reads it.

Both units passed relocation-aware verification, zero-assembly checks and the retail DOL SHA-1 check. The report and dashboard were regenerated.
