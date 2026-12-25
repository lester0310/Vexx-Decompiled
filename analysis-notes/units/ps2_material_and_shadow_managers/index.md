---
unit: game/ps2_material_and_shadow_managers
symbol: ps2_material_and_shadow_managers
status: near-match
score: 35/36
updated: 2026-12-24
levers: []
---

# ps2_material_and_shadow_managers

## Summary

Materials, lights and shadows on the GameCube, 0x801FEF00-0x80201EE8.

## Attempts

- 2026-12-24: 34/36, split from `enemies_world_combat_tail`; the history of the open functions is in that note.
- 2026-12-24 (Fable pass): 34 → 35 of 36. `fn_801FFBF0` exact, 496/496 (0 branch targets, 0 of 79 constants differ, lint 0 blocking). Two changes: (1) declaration order `lastTime, lastTimer,
  lastThrough, lastForce, lastShadowed` (5 of the 120 orders of these five give the retail start; the earlier passes only moved `lastForce` and `lastThrough`). `lastForce` stays the one on the
  stack and reload takes its -1 from the register of `lastThrough`. (2) `ActivateMaterial(material, 0, lastTime = client->time, lastTimer = client->timer)`: the timer is loaded after the
  `this` adjustment, as in retail. With only `lastTimer = ...` as argument it is exact too; only `lastTime = ...` gives 4. About 175 forms measured with `variants.py`.
  `verify_unit.py --all` still reports `FAIL` for 14 functions of this unit, also for ones that did not change; `check.py` and `constants.py` are the measure here, the coordinator should look at it.

## Blockers

- `fn_80200D58`: 13 of 170 differ (not part of this pass).
