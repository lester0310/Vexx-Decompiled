---
unit: game/actor_health_events
symbol: fn_800D416C
status: matched
score: 3/3
updated: 2026-12-22
levers: []
---

# actor_health_events

## Attempts

- 2026-12-22: Stock ProDG. The health increment is 29/30. The pointer comparison uses r11 instead of r0. Checking the actor field directly instead changes scheduling and scores 28/30. Names and field types are inferred.
- 2026-12-22: Verified 2/3 including relocations. Zero assembly and clean lint. Kept NonMatching.
- 2026-12-22: Additional accessor and guard order probes retained the 29/30 best result. No change to the compiled unit.
- 2026-12-22: fn_800D416C is CActor::GainHealth. Testing `!a->getHealth()` in the guard and reading `a->health` again after it gives 30/30. Promoted, DOL SHA-1 OK.
