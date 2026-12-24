---
unit: x_qsort
status: matched
score: 3/3
updated: 2026-12-24
---

# x_qsort

Sorting of `x_files`: `operator delete[]`, then the quicksort of 4.2BSD (`fn_80138964`, `fn_80138B24`). 0x80138938-0x80138D84 with its `.bss`.

## Attempts

- 2026-12-24: 3/3, promoted. The partition was exact on the first draft; the swap variable is `unsigned char`.
- 2026-12-24: the empty loop of the partition step is now a `do` loop with a body: still 112/112, lint 0 blocking.
