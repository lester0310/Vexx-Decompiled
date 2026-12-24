---
unit: player_portal_cross
status: matched
score: 1/1
updated: 2026-12-24
---

# player_portal_cross

`CPlayerObject::HandlePortalCrossed` (0x8018348C): turns the player with the portal, updates the camera, moves the carried actor and the
message to the new level and starts the short walk (`CVexxCinemaAI`). Owns `.rodata` 0x8027C144-0x8027C190.

## Attempts

- 2026-12-24: 1/1, promoted. 335/359 on the first full draft. What it took: `RotateY` with `x0`/`z0` locals; `Children()` accessor (the vector's address stays in a register); the cast compares `target == type`,
  with `target` read into a local after the call; `track->SetLevel(actor->Level())` for the order of the two track writes; `velocity` by reference for z only; and `-mps-float` for the 16 unused frame bytes.
