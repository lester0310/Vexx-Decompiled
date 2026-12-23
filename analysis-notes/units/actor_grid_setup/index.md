---
unit: game/actor_grid_setup
symbol: fn_800D7084
status: pending
score: 0/15
updated: 2026-12-22
levers: []
---

# Actor grid queries and setup

- 2026-12-22: Separated the grid queries, insertion and lifetime routines from the verified traversal code. The constructor and destructor matched in scratch instruction comparisons. GridForRadius and clear still differ. The source retains placeholders pending reconstruction.
