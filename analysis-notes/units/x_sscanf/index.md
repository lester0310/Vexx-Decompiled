---
unit: x_sscanf
status: matched
score: 3/3
updated: 2026-12-24
---

# x_sscanf

`x_crc32` (the loop of zlib), `x_atof_2` and `x_sscanf` (`fn_801393D8`). 0x80138EE4-0x801397F4. Uses `-mps-float`.

## Attempts

- 2026-12-24: 3/3, promoted. In `x_atof_2`, `value` is assigned inside each branch and one `double result` serves both paths; other forms swap r28-r30 (playbook).
