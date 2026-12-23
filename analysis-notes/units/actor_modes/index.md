---
unit: game/actor_modes
symbol: ResetModeInfo__6CActorFv
status: matched
score: 11/11
updated: 2026-12-22
levers: []
---

# Actor modes

## Attempts

- 2026-12-22: Retaining the mode pointer across the allocation test matched both setters. A separate name getter and an explicit local result reproduced the two empty-name returns. Both lookup functions iterate sentinel-terminated tables and reject entries with flag 1. Field and argument names are inferred.
- 2026-12-22: Stock ProDG verified 11/11 including branch relocations. Zero assembly and clean lint. Linked DOL SHA-1 OK. Updated report, dashboard and pending list.
