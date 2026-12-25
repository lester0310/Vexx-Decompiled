---
unit: engine_level_runtime_tail
status: near-match
score: 156/158
updated: 2026-12-24
---

# engine_level_runtime_tail

Copies of `x_std` container members, button bindings, minigame actors, 0x80251E30-0x80256F3C. Needs `-mps-float`.

## Attempts

- 2026-12-24: 155/158 from stubs. Open:
  - `fn_80253ECC` 143/143 instructions, 10 differ: retail keeps `usesAxis` in r8 and compares it twice; ours keeps the comparison in cr7. About 70 forms
    of the axis test and of the "restart the time" test were compiled, none is better.
  - `fn_80254298` (7) and `CActorInfoList<CActor, f>::Add` (2): retail reads `root.previous` before it stores the information of the new item. In
    the `-dS` dump our load depends on that store, because the item address (result of the placement `new`) has lost its alias base. Forms of the
    list, the pair, the constructor and the item pointer (about 45) keep the dependency.

- 2026-12-24 (match/leftovers): **`fn_80253ECC` 143/143**, 156 of 158 exact. Two changes together: the axis test is an inline function that returns `bool` (`UsesAxis(binding)`, name INFERRED) into a local, and the time test is
  `if (down && changed) time = 0; else if (!down && hadChanged) time = 0; else time += seconds;`. Each alone leaves 1 and 9 differences.
- Still open: `fn_80254298` (7) and `Add__25CActorInfoList...` (2), not worked on again; the history above (alias base of the new item) stands.

- 2026-12-24: split into four units by first callers: `minigame_container_copies` (70/70), `minigame_camera_list_copies` (11/12), `yabu_actor_list_copies` (16/17) and this unit (0x80254F64-0x80256F3C, 59/59, complete).
