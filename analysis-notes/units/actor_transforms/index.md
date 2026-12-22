---
unit: game/actor_transforms
symbol: SetRotations__6CActorFfff
status: matched
score: 12/12
updated: 2026-12-22
levers: [-mps-float]
---

# actor_transforms

## Attempts

- 2026-12-22: SetRotations saves f29–31 and needs an 80-byte frame versus 56 stock. Both scale setters save f31 and require 56 versus 48. Passing the scale floor by value to clampScale keeps it live across the max calls. Applied the existing actor_gravity precedent of eight extra bytes per saved FPR, documented in [the paired-single sweep](../../sessions/2026-12-18-mps-float-pad-sweep.md). Field names and layouts are inferred.
- 2026-12-22: Verified 12/12 including relocations. Zero assembly and no lint findings. Linked DOL SHA-1 OK. Regenerated report, dashboard and pending list.
