---
unit: game/mesh_animation_defaults
symbol: CMesh::SetAnimation
status: matched
score: 49/49
updated: 2026-12-22
levers: []
---

# mesh_animation_defaults

## Summary

Mesh defaults from 0x800FB89C through 0x800FBB90. The nested index tests preserve the sentinel comparison. MeshParts::at returns a const reference to keep the indexed load in base-first order. The last float is the start of a 0xEC-byte symbol. Three method names use symfix. Retail assumes a valid index in fn_800FB9A4 when data is present.

## Attempts

- 2026-12-22: Stock ProDG verify_unit.py --all 49/49 exact. asmcheck 0, DOL SHA-1 OK, report and dashboard regenerated.
