---
unit: game/collision_cylinder_damage_bridge
symbol: collision_cylinder_damage_bridge
status: matched
score: 21/22
updated: 2026-12-21
levers: []
---

# collision_cylinder_damage_bridge

## Summary

Ground info, octree collision part and sphere collision part.

## Attempts

- 2026-12-21: Wrote all functions; -mps-float. Open: fn_801231F8 62/71, center.x and center.z swap f9 and f10 (center.z has the shorter live range in local-alloc; retail needs it equal or longer). About 2,000 forms tried. Levers: a reset() inline in the constructor puts the first store before the constants; height through an inline accessor gives the second temporary its own stack slot; name the difference before building the vector (float drop = top - point.y) to keep the copied y register. .rodata when done: 0x8026E40C-0x8026E48C plus 0x8026E3C0. Result: matched, 21/22.
