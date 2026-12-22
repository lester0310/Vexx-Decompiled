---
unit: game/mesh_resource_time_events
symbol: CMeshResource::__ct
status: pending
score: 0/14
updated: 2026-12-22
levers: []
---

# mesh_resource_time_events

## Summary

The remaining mesh resource and event functions begin at 0x800FBB90. Recovered the word getter at offset 48.

## Attempts

- 2026-12-22: Stock ProDG verify_unit.py --all 1/42 exact.
- 2026-12-22: Split the nine cache lifetime and eviction methods out at 0x800FDA48. Remaining score 1/33.
- 2026-12-22: Split actor time events and animation cache lookups. Mesh and splitting plane code remains at 1/23.
- 2026-12-22: Frame access is now in animation_frame_blocks and the four plane functions in splitting_planes. Remaining 14 functions are stubs.
