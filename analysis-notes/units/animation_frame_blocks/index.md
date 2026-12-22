---
unit: game/animation_frame_blocks
symbol: fn_800FCBC4
status: matched
score: 5/5
updated: 2026-12-22
levers: []
---

# Animation frame blocks

The single-block lookup callback allocates space, resolves the handle and calls fn_800FC658. fn_800FCC7C computes a frame offset within that block. Frame and channel field names are inferred.

## Attempts

- 2026-12-22: Expressing the byte stride as frames << 2 retained the last-block branch. Stock ProDG matched all 5 functions (93 instructions), asmcheck 0, DOL SHA-1 OK. Regenerated report, dashboard and pending list.
