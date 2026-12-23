---
unit: game/actor_lifecycle
symbol: End__6CActorFv
status: matched
score: 12/12
updated: 2026-12-22
levers: [-mps-float]
---

# actor_lifecycle

## Attempts

- 2026-12-22: The timer setter saves f31. Its stock frame is 24 bytes versus 32 retail, matching the actor_gravity precedent for -mps-float. The nested mesh accessor preserved the null path. Both empty hooks are single blr instructions in retail. Names and field types are inferred.
- 2026-12-22: Verified 12/12 including relocations. Zero assembly and clean lint. Linked DOL SHA-1 OK. Refreshed report and dashboard.
