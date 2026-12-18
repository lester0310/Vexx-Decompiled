---
unit: game/bucket_core
symbol: fn_80207BE0, fn_80207DF8
status: matched
score: 134/134, 97/97
updated: 2026-12-17
levers: [per-branch-locals-crossjump, shared-member-expression-crossjump]
---

# bucket_core

## Summary

Memory bucket allocate (`fn_80207BE0`) and free (`fn_80207DF8`). Previously a
231-instruction top-level asm block; now pure C++ with 0 asm.

## Attempts

- 2026-12-17: Host C++ branch compiled for GC was 476/536 and 432/388 bytes.
  - `pop_slot` returns through `if/else` with a `result` local (retail `li r3,0` in the else arm).
  - `add_page` empty case writes `next` then `previous` (retail stores `previous` first).
  - `fn_80207DF8`: keep `BucketPageList *empty = &bucket->empty` for the retained-count
    check but call `add_page(bucket->empty, page)`. Both inlined `add_page` copies then use
    `r10` for the list and GCC cross-jumps them, as retail does (432 → 388 bytes, OK 97/97).
  - `fn_80207BE0`: give each branch its own `page` variable (`if (BucketPage *page = ...)`).
    The call-result page no longer pulls the shared pseudo into `r3`, so branches 1 and 2 use
    `r7` and cross-jump (OK 134/134).
  - Gates: verify OK, asmcheck 0, DOL SHA-1 OK.

## Sources

- [Asm removal session](../../sessions/2026-12-17-asm-removal-allocators.md)
