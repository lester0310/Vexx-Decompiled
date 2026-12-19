---
unit: game/fn_8015af68
symbol: fn_8015AF68
status: matched
score: 435/435
updated: 2026-12-18
levers: [mps-float, non-const-extern-hoist, ternary-clamp-inline, do-while-0-fpr-weight, playbook-row-128, const-ptr-read-order]
---

# fn_8015af68

## Summary

`fn_8015AF68` (1740 B, 435 insns). Matches 435/435 in pure ISO C++98 with
`extra_cflags=["-mps-float"]` (frame -120 vs -96: paired-single halves of `f29–f31`).

## Attempts

- 2026-12-18 (matched 435/435, promoted): pure ISO C++98, 0 asm:
  1. Needs `-mps-float` in `configure.py`.
  2. Semantic fixes vs old draft: `switch (state764)` cases 0/2/3 test `condR11 && !active`, case 2 uses `else if`, final branch is `if (!condR11) { 708=0; 720=0; } else fn_8015BC3C(...)`; added missing `else { *(float*)(self + 116) = zero; }` at `0x1c4` (tail-merges onto `stfs f0,116(r31)` at `0x1fc`); `lbl_802751F0` as non-const `AnimEntry[]` + `switch (*(int*)(self + 80))`; `lbl_802752A4`/`lbl_802752A8` non-const so their addresses stay in `r30`/`r29` across `x_frand__Fff`; flipped `if (f29 > lbl_80275298)` branch order and store orders (`case 0`: 768,764,760; `case 3`: 768,764,760; tail: 708,720).
  3. Compiler levers: `Clamp(v, lo, hi)` ternary inline for both clamps; `do{}while(0)` loop weighting on `p512+4` (3x) and `p512+8` (4x) loads so `hi`/`v` beat `lo`/`res` in `global.c`; playbook row 128 (`r11` cleared inside `if (has2096)`) for `addi r11,r31,144; mr r26,r11; stfs f0,4(r11)`; `const float* po = &lbl_80275298;` + `do { cur116 = *(float*)(self + 116); } while (0);` for `lis r9; lfs f13,116(r31); lfs f12,0(r9)`.
  4. `verify_unit.py --all` → `OK fn_8015AF68 435/435`, `asmcheck.py` → 0 asm.

## Blockers

- None (matched 435/435).
