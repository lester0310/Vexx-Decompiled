---
unit: game/actor_time_events
symbol: CTimeEvents::UpdateTimeEvents
status: matched
score: 8/8
updated: 2026-12-22
levers: [-mps-float]
---

# Actor time events

This unit dispatches actor and animation links. Time links wrap after their configured duration. Animation links refresh when the animation changes.

## Attempts

- 2026-12-22: Stock frames were 24 and 40 bytes in the two update methods. Retail uses 32 and 56 bytes for one and two saved FPRs. Applied the existing actor_gravity precedent in the [paired-single sweep](../../sessions/2026-12-18-mps-float-pad-sweep.md). With -mps-float the verifier gave 8/8 exact, asmcheck 0 and DOL SHA-1 OK. Report and dashboard regenerated.

The source file was `actor_time_events.cpp` until 2026-12-26; it is `TimeEvents.cpp` now.
