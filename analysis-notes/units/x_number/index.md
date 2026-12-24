---
unit: x_number
status: matched
score: 2/2
updated: 2026-12-24
---

# x_number

`x_atoi` and `x_atof`. 0x80139E08-0x80139F10. The digit reader is an inline function in `x_scan.hpp`, shared with `x_sscanf`.

## Attempts

- 2026-12-24: 2/2, promoted. A number times ten is `(v << 3) + (v << 1)` in the source: `v * 10` gives `mulli`.
