# Request: spare copies of inline functions, for the small actors (2026-12-26)

Kind: known (`Particle`, `Creature`): put the unused separate copy of an inline function in `.stripped`, which `symfix.py` removes. **Answered on 2026-12-26, see the decision at the end.**

**Where:** `PlayerLineMonitor` (`ComputeLineEndPoints`), and constructors that retail only has expanded in the maker: `YabuGuard`, `CinemaDarby` (3), `Tracker`, `WindShip`, `Attachment` (`CAttachment`), `Generator`,
`DialogBackground` (`CWings`).

## 1. Levers and results

| Form | Result |
|---|---|
| `PlayerLineMonitor`, 23 forms of `TurnOn` without the exception | at best 36 of 53 instructions; two words of `.rodata` (0 and 1, at 0x80286C54) always missing |
| the same with `ComputeLineEndPoints` as an inline function, its copy in `.stripped` | `TurnOn` 53 of 53, `.rodata` 288 of 288 bytes |
| the form that is on `main` | exact, but through labels and pointers for the numbers; the file cannot own its last 28 bytes |
| `CinemaDarby`, inline constructors below the class; no `#pragma implementation` in the file | 3 extra functions (21, retail has 18) |
| `WindShip`, constructor in the class; with `#pragma implementation` | 1 extra function (5, retail has 4) |
| `YabuGuard` with the constructor's copy in `.stripped` | the maker is 30 of 30 with `new CYabuGuard(...)`; `.rodata` has the size of retail (612), but one 0 stands at another place in this test |
| the forms that are on `main` | exact; the maker calls the base constructor and stores the method table by hand |

Traces in retail: the two words at 0x80286C54, and the 0 at 0x802867B4 in `YabuGuard`, which no code reads. Without the exception they need labels.

## 2. Earlier approvals

`Particle` (`RenderParticle`, `DiffersFromOne`, 2026-12-23) and `Creature` (`DensityOf`, `LeaveStun`, and the stand-in `UnreadProperties`, 2026-12-26, open for the owner's review). This case is like the first four functions. It is stronger in one
point: the names are not guesses. The PS2 build has `ComputeLineEndPoints__18CPlayerLineMonitorFv` and the constructors as separate functions. No stand-in is needed.
The other files have no trace in `.rodata`, because their constructors have no numbers. For them the evidence is only the expanded maker and the PS2 function.

## 3. What the code does, and a port

The functions run, expanded in their callers: one computes the two ends of the line of a monitor, the others make an actor. The exception only removes a copy that nothing calls. `MATCHING_BUILD` guards the attribute; a port leaves it
undefined and keeps every function. Without the exception, a port has to replace each written-out maker.

## Decision, 2026-12-26 (coordinating session, by delegation; to be reviewed by the project owner)

- **`PlayerLineMonitor`: approved.** Checked in the retail image: 0 and 1 at 0x80286C54, right after the same pair of the constructor and before the pair that `TurnOn` reads, and no code refers to them.
  The form on `main` needs labels and pointers for its numbers. Condition: the file owns its `.rodata` up to 0x80286C68, the labels and pointers go, and all gates pass.
- **`YabuGuard`: not approved now.** The trace is real (the 0 at 0x802867B4), but in the test one constant stands at another place, so the form is not exact. Send it again when `.rodata` is identical.
- **`CinemaDarby`, `Tracker`, `WindShip`, `Attachment`, `Generator`, `DialogBackground`: refused.** An exact form without the exception is on `main`, and retail has no trace of the copies. The evidence shows
  that the constructors were inline, not why their copies are missing. Mark the written-out makers with a comment for the port, with the constructor that they stand for.

**Correction, 2026-12-26 (after the decision):** the row of `WindShip` said "with and without the pragmas". That was wrong: it was only built with them. `CinemaDarby` is the case without them. No file was built both ways, so the
pragmas are not ruled out as a lever for a single file. `Tracker`, `Attachment`, `Generator` and `DialogBackground` (`CWings`) were not tested with a real constructor at all. This does not touch `PlayerLineMonitor`.
