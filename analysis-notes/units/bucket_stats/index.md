---
unit: bucket_stats
status: matched
score: 3/3
updated: 2026-12-24
---

# bucket_stats

Statistics and constructor of `CMemoryBucket`, 0x80207F7C-0x8020838C.

## Attempts

- 2026-12-24: 3/3, promoted. The array of lists is `const ... * const lists[4]`: only a constant array is built in a temporary and copied. The last column prints a local that is never counted (retail has a separate zero for it).
