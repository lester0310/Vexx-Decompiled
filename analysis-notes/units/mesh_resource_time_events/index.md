---
unit: game/mesh_resource_time_events
symbol: CMeshResource::__ct
status: matched
score: 4/4
updated: 2026-12-22
levers: []
---

# mesh_resource_time_events

## Summary

The four CMeshResource functions manage materials, owned objects and the texture readiness callback. The original unit name predates the time-event split.

## Attempts

- 2026-12-22: Stock ProDG verify_unit.py --all 1/42 exact.
- 2026-12-22: Split the nine cache lifetime and eviction methods out at 0x800FDA48. Remaining score 1/33.
- 2026-12-22: Split actor time events and animation cache lookups. Mesh and splitting plane code remains at 1/23.
- 2026-12-22: Frame access is now in animation_frame_blocks and the four plane functions in splitting_planes. Remaining 14 functions are stubs.
- 2026-12-22: Split off morph_stream. Direct member access through x_std::vector and virtual delete produced the retail destructor loop. Stock ProDG 4/4 exact, asmcheck 0, lint 0 blocking, DOL SHA-1 OK. Refreshed report and dashboard.
