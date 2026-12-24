---
unit: engine_level_runtime_tail
status: near-match
score: 155/158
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
