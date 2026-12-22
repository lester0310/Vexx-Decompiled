---
unit: game/resource_pak_release
symbol: resource_pak_release
status: matched
score: 2/2
updated: 2026-12-22
levers: []
---

# resource_pak_release

## Summary

`fn_0x80227F8C` and `fn_0x802280EC`: drop one user of a pack and release its entries. Split from `resource_pak_manager`.

## Attempts

- 2026-12-21: both 84/88; only r8/r10 are swapped between the searched pack and the list end. About 850 forms were scored (search helpers, iterator comparison and increment, end taken before the loop, `while` loops); none swaps them.
- 2026-12-22: matched, `2/2`. PS2 name: `TResourceManager<T>::UnLoadResourcePakFile(unsigned int)`. The argument is a
  handle, copied to a local `ResourcePak*`. With a pointer argument the first scheduling pass moves the copy one place
  and r8/r10 swap.
