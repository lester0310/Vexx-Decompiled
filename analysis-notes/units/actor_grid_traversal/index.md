---
unit: game/actor_grid_traversal
symbol: RemoveActor__20CActorCollisionGridsFR6CActorRPCv
status: matched
score: 10/10
updated: 2026-12-22
levers: []
---

# Actor grid traversal

The entry stores a one-based grid number in the high byte and a cell index in the low 24 bits. Render entry 0x7fffffff selects the overflow list. The actor link and result buffer layouts are inferred from offsets.

- 2026-12-22: Returning the indexed grid pointer by const reference reproduced the indexed load operand order. An empty allocator constructor avoided initializing unused storage. Both list erase calls use their retail template names via symbol fixups.
- Stock ProDG matched all ten routines including relocations. No assembly or lint findings.
