# PlayerLineMonitor

- **Class:** `CPlayerLineMonitor`, tells a listener how far the player is along a line
- **Range:** 0x801E4DC8-0x801E5550, 11 functions; `.rodata` 0x80286B48-0x80286C68; `.data` 0x802CEC38-0x802CEF50 (its method table); `.bss` 0x8031ECE0-0x8031ECE8
- **State:** 11 of 11 exact, `.rodata` 288 of 288 bytes, no labels or pointers for the numbers

## Exception

`ComputeLineEndPoints` is an inline function whose unused separate copy goes in `.stripped`, behind `MATCHING_BUILD`. Approved on 2026-12-26 by the coordinating session, by delegation; **to be reviewed by the project owner**.
Request, results and decision: [`2026-12-26-request-spare-copies.md`](../../sessions/2026-12-26-request-spare-copies.md). A port leaves `MATCHING_BUILD` undefined and keeps the function.

## Attempts

- 2026-12-26: written as a class in the order of retail; the file makes its own method table. 23 forms of `TurnOn` without the exception: at best 36 of 53 instructions, and the 0 and 1 at 0x80286C54 are missing.
- 2026-12-26: with `ComputeLineEndPoints` (the name is from the PS2 build) and its copy stripped: `TurnOn` 53 of 53, `.rodata` equal, `main.dol` equal.
