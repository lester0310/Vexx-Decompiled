---
unit: game/actor_collision_placement
symbol: FindNextCause__6CActorCFR18CLinkCauseIterator
status: partial
score: 11/38
updated: 2026-12-22
levers: []
---

# Actor link and placement work

- 2026-12-22: After splitting out spawning, direction and transitions, the remaining unit verifies 11/38. Of the 13 functions from 0x800D5F80 through 0x800D635F, nine match. The state notification at 0x800D6044 scores 31/39. The mesh guard scores 9/11. Link iteration scores 24/31 and 33/36 with scheduling and comparison operand differences. The structure layouts and signatures remain provisional.
- 2026-12-22: Kept NonMatching. Assembly and lint checks clean.
- 2026-12-22: Extracted actor_particle_following and actor_link_state. All 13 link functions now match. This file retains 0x800D6360–0x800D6824.
