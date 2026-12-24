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
- 2026-12-24: `lint_fakes.py` reports two `empty-block` findings here: the plain `while (*p++) {}` and `while ((*to++ = *from++) != 0) {}` loops. They do
  their work in the condition, as in the matched `x_string` and `x_strcat`, so they are false positives. Forms with a loop body are not exact
  (best: 1048 of 1052 bytes).
