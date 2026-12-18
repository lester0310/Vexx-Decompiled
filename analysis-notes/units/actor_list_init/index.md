---
unit: game/actor_list_init
symbol: __ct list<safe_ptr<CActor>>
status: blocked (demoted)
score: 28/56 bytes (plain C++); best volatile form 7/14
updated: 2026-12-17
levers: [empty-class-byte-copy]
---

# actor_list_init

## Summary

List constructor. Demoted to `NonMatching` on 2026-12-17 and the inline asm removed; the source is the plain C++ body (28/56 bytes).

## Attempts

- 2026-12-17: About 150 candidates. Best pure C++ is a volatile char copy at 6/14 (all instructions present, register and store order differ). Kept the asm source; see blocker notes.

- 2026-12-17 (retry with the new playbook levers): 300+ more candidates.
  - By-value inline helper taking the allocator (`use_alloc(A)`, `init_root(A, R *)`): copy elided, no frame (28/56 or 40/56).
  - Allocator given a 1-byte member (scratch header only): copies still deleted as dead, even when passed by reference to an inline no-op.
  - Second view of `this` (`list *self = this`) and a separate `root_storage *r`, across every store order and copy position with the `volatile char` copy (288 shapes): best 7/14 aligned, 5/14 exact. The byte load stays after the zero stores and registers rotate.
  - No substantial gain, so the unit was demoted per the user's instruction.

## Sources

- [Asm removal session](../../sessions/2026-12-17-asm-removal-allocators.md)
