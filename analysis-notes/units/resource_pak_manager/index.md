---
unit: game/resource_pak_manager
symbol: resource_pak_manager
status: matched
score: 28/28
updated: 2026-12-21
levers: []
---

# resource_pak_manager

## Summary

Resource table members (packs, handles) and `x_std` container members. Cut on 2026-12-21 into this unit, `fn_80227A94`, `resource_pak_release` and `resource_handle_members`.

## Attempts

- 2026-12-21: wrote the unit on `resource_table.hpp`, `x_list.hpp` and `x_vector.hpp`. Result: 40/46 strict.
  - `fn_80226BF0`, `fn_80226F2C`, `fn_80227268` (one body, 484/496 bytes): the pack arm's loop is exact. Retail
    copies `index * 20` to a second register at the start of the pack arm and after the wait call, and loads a fresh 0
    for `pak = 0`. Ours reuses the known-zero `pak` register. Ruled out: bool flags, inline helpers for either arm,
    early returns, `do/while (0)`, `switch`, reference and copy locals. Reusing one variable for `pak` and the
    resolved data gives the fresh 0 (score 0.846) but not the copies, and is not plausible source, so it was not kept.
  - `fn_0x80227F8C`, `fn_0x802280EC` (84/88): only r8/r10 are swapped between the searched pack and the list end.
  - `fn_80227A94` (916/920 bytes): range insert of strings; the `int` version of the same template is exact.
- 2026-12-21 (second pass): the three unload functions are exact. The final `pak = 0` and `state = 0xFFFD` run on
  every path, and the byte count is read through `ResourcePak::Size()`. Result: 43/46. For `fn_80227A94` a
  declared-only string constructor or assignment changes nothing; retail keeps one more condition in cr4.
- 2026-12-21 (cut): the format string is read through `lbl_8025B0AC`; owning it makes the link order circular.
- 2026-12-21: The unit was cut around three functions that stay open: fn_80227A94 and the two in resource_pak_release. The unload functions match once the final clear runs on every path. Result: matched, 28/28.
