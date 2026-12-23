---
unit: game/actor_creation_lookup
symbol: FindCreationInfo__13ActorCreationFPCcPCQ213ActorCreation13CCreationInfoi
status: matched
score: 6/6
updated: 2026-12-22
levers: []
---

# Actor update helpers and creation lookup

- 2026-12-22: Returning the target position by value and reading the actor position by reference reproduced the two vector temporaries. The creation lookup uses a case-insensitive binary search. Unnamed fields remain inferred.
- Verified 6/6 with stock ProDG, including relocations. Clean lint, zero assembly and linked DOL SHA-1 OK. Refreshed progress files.
