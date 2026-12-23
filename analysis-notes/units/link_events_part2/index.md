---
unit: game/link_events_part2
symbol: link_events_part2
status: matched
score: 162/162
updated: 2026-12-23
levers: [return-type-of-callee, literal-in-inline-member, chained-assignment, result-variable]
---

# link_events_part2

## Summary

Second part of the link events file: the `CLinkEventTo...` classes (change mode, spawn an actor, shake the screen and others). The first part is still in `scene_particles_link_events_suite` (`src/game/link_events_tail.cpp`). Range 0x8006C578-0x800708D8.

## Attempts

- 2026-12-23: 130 exact by `range_check.py` when the agents stopped, 32 open. Main fixes: the real return types of `x_std::string::operator=`, constructors and `x_memset` (`fn_8006C578`, `fn_8006CB84`, `fn_8006FD0C`);
  literals inside inline members (`fn_8006D3C0`, `fn_80070604`, `fn_8006C7AC`); a `Text()` accessor on the local string class (`fn_8006DEC4`). `verify_unit.py --all` → 162/162 OK, `asmcheck.py` 0, DOL SHA-1 OK.

## Blockers

None.

## Sources

- Split out of `scene_materials_navigation_suite`: [its history](../scene_materials_navigation_suite/index.md).
- Levers: section "Materials, navigation and post effects" of the [playbook](../../evidence/compiler-lever-playbook.md).
- First draft: [note](../scene_materials_navigation_suite/2026-12-23-materials_links.md).
