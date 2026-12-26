---
unit: game/actor_type_list
symbol: actor_type_list
status: matched
score: 12/12
---

# actor_type_list

## Summary

`CActorTypeList`: loads the `.atr` files and keeps the list of actor types. Range 0x800DC15C-0x800DCD78, .rodata 0x802683C8-0x80268684.

## Attempts

- 2026-12-23: matched, 12/12 (DOL SHA-1 OK, 0 asm). It was 11/12: the first virtual call of `AddTypeInfo` loaded `lha` before `lwz`. The cause was
  not the call but a missing `parser.next()` after the first message: retail merges that call with the one of the error clause, so only the
  target of a branch showed it. The free functions are now methods of the class, and the small ones are deferred inlines.

## Blockers

None.

## Sources

- Lever: "Order of the two loads of a virtual call" in the [playbook](../../evidence/compiler-lever-playbook.md).

The source file was `actor_type_list.cpp` until 2026-12-26; it is `ActorTypeList.cpp` now.
