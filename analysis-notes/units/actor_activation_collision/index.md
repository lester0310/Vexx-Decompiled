---
unit: game/actor_activation_collision
symbol: SetCollision__6CActorFfi
status: matched
score: 2/2
updated: 2026-12-22
levers: [-mps-float]
---

# actor_activation_collision

## Attempts

- 2026-12-22: SetCollision saves f31 and requires a 40-byte frame versus 32 stock. Explicit integer predicates reproduce the timer and collision checks. Applied the existing actor_gravity precedent of eight extra bytes per saved FPR, documented in [the paired-single sweep](../../sessions/2026-12-18-mps-float-pad-sweep.md). Field names and layouts are inferred.
- 2026-12-22: Verified 2/2 including relocations. Zero assembly and no lint findings. Linked DOL SHA-1 OK. Regenerated report, dashboard and pending list.
