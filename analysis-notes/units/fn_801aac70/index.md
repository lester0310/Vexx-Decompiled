---
unit: game/fn_801aac70
symbol: fn_801AAC70
status: matched
score: 190/190
updated: 2026-12-21
levers: [operator float*, cross-jumped call, -mps-float, rodata split]
---

# fn_801AAC70

## Attempts

- 2026-12-21: 190/190. `-mps-float`, own `.rodata` 0x80280D20-0x80280D38. The range starts at the
  1.0 that `csun_setup` reads, because the int-to-float double needs 8-byte alignment; that
  constant is defined here by name.
- Matrix elements are written through `operator float*()`. A direct `m[i]` member store is a
  struct access, so GCC folds the address and never reloads the sine/cosine locals; retail
  keeps the pointer in r31 and reloads them after each store.
- `angle = x_ModAngle__Ff(...)` is written in both branches. GCC merges the two calls after
  register allocation, which is what leaves the extra `fmr f1,f30`.
- `angle` starts at 0.0 and the `period <= 0` test shares that register.
- The point transform copies x, y, z to locals and writes each component in turn.

## Blockers

- None (resolved 2026-12-21).
