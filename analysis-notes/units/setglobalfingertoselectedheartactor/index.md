---
unit: game/setglobalfingertoselectedheartactor
symbol: SetGlobalFingerToSelectedHeartActor
status: matched
score: 234/234
updated: 2026-12-21
levers: [inline wrap helper, constructed reference object, symbol fixup]
---

# SetGlobalFingerToSelectedHeartActor

## Attempts

- 2026-12-21: rewritten around an inline that wraps the world and heart counters through `int&`.
  A name object whose constructor formats the text gives the late `addi r31,r1,8`. A small struct
  that takes the owner in its constructor gives `cmpwi` before `li r31,0`.
  `verify_unit.py` → `234/234`.

## Blockers

- None (resolved 2026-12-21).
