---
unit: game/spawnshadowlegion_q26bosses15cbasenormalyabufrc7vector3
symbol: SpawnShadowLegion__Q26Bosses15CBaseNormalYabuFRC7vector3
status: matched
score: 170/170
updated: 2026-12-21
levers: [-mps-float, own rodata, int-returning link]
---

# SpawnShadowLegion__Q26Bosses15CBaseNormalYabuFRC7vector3

## Attempts

- 2026-12-21: rewritten with inline vector methods. `-mps-float` gives the 152-byte frame. `y = 0` is
  inside the normalise method, which makes the store go through the pointer. Declaring
  `link__t8safe_ptr1Z6CActorP6CActor` as returning `int` puts `mr r4` before `addi r3`. The life time
  must be a parameter of an inline so its constant stays in `f30`. `verify_unit.py` → `170/170`.

## Blockers

- None (resolved 2026-12-21).
