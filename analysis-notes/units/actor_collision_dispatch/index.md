---
unit: game/actor_collision_dispatch
symbol: fn_800D3EE8
status: matched
score: 2/2
updated: 2026-12-22
levers: []
---

# Actor collision dispatch

- 2026-12-22: The forwarding function matches 8/8. The virtual call scores 14/18. The null branch is reversed and the first argument stays in r3. A local result and pointer return variants produced an extra move. Kept NonMatching with clean lint and zero assembly.
- 2026-12-22: The PS2 build names these CActor::SendMessageTo and CActor::SendMessageFrom, with five arguments. Declaring the three pass-through arguments and `int handled = 0; if (to) handled = ...` gives 18/18. A one-pass `for` loop also gave 18/18 with the old two-argument signature; it was rejected as a disguised `do { } while (0)`. Promoted, DOL SHA-1 OK.
