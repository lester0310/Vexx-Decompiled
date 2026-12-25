---
unit: game/link_event
symbol: fn_800595BC
status: match
score: 36/36
updated: 2026-12-24
levers: []
---

# link_event

## Attempts

- 2026-12-24: 36/36. `fn_800595BC` (`CLinkEvents::Start`) exact, from 88 of 389 different: in the parent loop of `CLinkEvent::Send` the first actor is `CActor* const start`.
  Without the `const`, the compiler keeps one register less and the whole allocation moves.
