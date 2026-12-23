---
unit: game/actor_collision_placement
symbol: SetCollisionGridPlacement__6CActorFv
status: matched
score: 16/16
updated: 2026-12-22
levers: [-mps-float]
---

# Actor link and placement work

- 2026-12-22: After splitting out spawning, direction and transitions, the remaining unit verifies 11/38. Of the 13 functions from 0x800D5F80 through 0x800D635F, nine match. The state notification at 0x800D6044 scores 31/39. The mesh guard scores 9/11. Link iteration scores 24/31 and 33/36 with scheduling and comparison operand differences. The structure layouts and signatures remain provisional.
- 2026-12-22: Kept NonMatching. Assembly and lint checks clean.
- 2026-12-22: Extracted actor_particle_following and actor_link_state. All 13 link functions now match. This file retains 0x800D6360–0x800D6824.
- 2026-12-22: Matched all remaining grid, material and animation functions. The material update saves f31 and needs a 48-byte frame versus 40 stock. Applied the same eight bytes per saved register precedent as actor_gravity. Verified 16/16 including relocations, no assembly or lint findings, linked DOL SHA-1 OK. Refreshed report and dashboard.
