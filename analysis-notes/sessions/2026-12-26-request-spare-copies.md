# Request: spare copies of inline functions, for the small actors (2026-12-26)

Kind: known (`Particle`, `Creature`): put the unused separate copy of an inline function in `.stripped`, which `symfix.py` removes. **Not on `main`; waits for an answer.**

**Where:** `PlayerLineMonitor` (`ComputeLineEndPoints`), and constructors that retail only has expanded in the maker: `YabuGuard`, `CinemaDarby` (3), `Tracker`, `WindShip`, `Attachment` (`CAttachment`), `Generator`,
`DialogBackground` (`CWings`).

## 1. Levers and results

| Form | Result |
|---|---|
| `PlayerLineMonitor`, 16 forms of `TurnOn` without the exception | at best 36 of 53 instructions; two words of `.rodata` (0 and 1, at 0x80286C54) always missing |
| the same with `ComputeLineEndPoints` as an inline function, its copy in `.stripped` | `TurnOn` 53 of 53, `.rodata` 288 of 288 bytes |
| the form that is on `main` | exact, but through labels and pointers for the numbers; the file cannot own its last 28 bytes |
| `CinemaDarby`, constructors inline in the class or below it | everything exact, but 3 extra functions (21, retail has 18) |
| `WindShip`, the same with and without the pragmas | 1 extra function (5, retail has 4) |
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
