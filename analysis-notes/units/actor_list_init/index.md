---
unit: game/actor_list_init
symbol: __ct list<safe_ptr<CActor>>
status: matched
score: 14/14
updated: 2026-12-21
levers: [empty-class-byte-copy, member-initializer, explicit-instantiation]
---

# actor_list_init

## Summary

The actor list constructor builds an empty circular list. The root owns an allocator and two links. The root constructor initializes the allocator and clears the links, then the list constructor links the sentinel to itself and clears the count. All 56 bytes match in C++98.

## Attempts

- 2026-12-17: About 150 candidates. Best pure C++ is a volatile char copy at 6/14 (all instructions present, register and store order differ). Kept the asm source; see blocker notes.

- 2026-12-17 (retry with the new playbook levers): 300+ more candidates.
  - By-value inline helper taking the allocator (`use_alloc(A)`, `init_root(A, R *)`): copy elided, no frame (28/56 or 40/56).
  - Allocator given a 1-byte member (scratch header only): copies still deleted as dead, even when passed by reference to an inline no-op.
  - Second view of `this` (`list *self = this`) and a separate `root_storage *r`, across every store order and copy position with the `volatile char` copy (288 shapes): best 7/14 aligned, 5/14 exact. The byte load stays after the zero stores and registers rotate.
  - No substantial gain, so the unit was demoted per the user's instruction.

- 2026-12-21 — **14/14**. The particle list in [engine_actor_list_clear_bridge.cpp](../../../src/game/engine_actor_list_clear_bridge.cpp) suggested a root constructor taking the allocator by value. Initializing the root with the list constructor's argument and copying it in the root's member initializer emits the byte load and store. With the member initializer omitted the copy disappears. Instantiating the entire class produced the correct 14 instructions followed by a separate nine-instruction root constructor. Instantiating just the list constructor removed the extra symbol.

## Verification

Both the default flags and `-mps-float` produced identical objects and passed relocation-aware verification. The default flags remain in use. The assembly count and fake-match lint findings are both zero. All 18 other objects depending on the header were byte-identical after rebuilding. The linked DOL SHA-1 is `8b48e23a123a4a5509f5ee924bda11bfc780b76e`.

## Sources

- [Asm removal session](../../sessions/2026-12-17-asm-removal-allocators.md)
