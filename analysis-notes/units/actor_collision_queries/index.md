---
unit: game/actor_collision_queries
symbol: fn_800D3DC0
status: matched
score: 4/4
updated: 2026-12-22
levers: [-mps-float]
---

# actor_collision_queries

## Attempts

- 2026-12-22: Stock ProDG. The forwarding call matches. The virtual query is 14/18 with the null branch reversed. Four sphere and scale queries remain stubs. Names and field types are inferred.
- 2026-12-22: Verified 1/6 including relocations. Zero assembly and clean lint. Kept NonMatching.
- 2026-12-22: Moved the two dispatch functions to actor_collision_dispatch. An integer flag initialized to one and cleared for a missing mask reproduced the collision checks. The local-space test saves f31 with a 56-byte retail frame versus 48 stock. Used the actor_gravity precedent of eight extra bytes per saved FPR. All four geometry functions verified with relocations. Clean lint, zero assembly, linked DOL SHA-1 OK. Regenerated report and dashboard.
