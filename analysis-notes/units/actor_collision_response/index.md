---
unit: game/actor_collision_response
symbol: CActor (42 functions, 0x800BA00C-0x800C23E4)
status: near-match
score: 40/42
updated: 2026-12-24
levers: [mps-float, constant-from-inline-function, inline-clear, cross-jump]
---

# actor_collision_response

## Summary

The core of `CActor`: construction, setup, the update of one frame, movement and the response to collisions. 40 of 42 functions are exact.
The unit needs `-mps-float`. The types are in `src/game/actor_collision_response.hpp`; most member names are inferred from their use.

## Attempts

- 2026-12-24: all functions written, 1 to 40 of 42 exact (`check.py`). The addresses and the 205 constants of the exact functions other than
  `fn_800C13C0` agree with retail (compared with a script; `verify_unit.py` shows `FAIL` for functions with constants while the unit does not own its `.rodata`).
- 2026-12-24: the ramp in `UpdateBasicPhysics` divides by `0.3f - 0.1f` (0x3E4CCCCE), not by `0.2f`.

## Blockers

- `Update__6CActorFf` (1599 instructions): 34 instructions of real difference; `check.py` shows 213 because our frame is 16 bytes larger. What differs:
  - Frame 4536, retail 4520. A slot of 12 bytes too many: the temporary of the first `Angles()` in the platform block is at r1+4160, retail 4144.
    Everything after it moves. The slot is free with both `operator*` statements of the push block removed, or with the local `push` removed.
    Best idea: find what the unused local `push` is in the original (retail stores 0, then `m_vector296`, and never reads it).
  - Clear of the angles at instruction 478: retail stores y and z through r27 (the address), ours directly. Tried: return of a named vector, `SetAll`,
    `Set`, a ternary, an output parameter, a clear function (14 forms). A local in `Update` with `if`/`else` gives the right stores for the zeros, but the copy of `m_angles` then also goes through r27.
  - `m_specialties` in the tests of `m_turnTimes` and of the platform (instructions 493, 517, 620): retail loads it directly into r11, ours into r0
    and copies. Tried: a search over six spellings of the accessor at each of the 14 places (several hundred combinations, best 2 instructions less). Best idea: the
    copy at 493 (`mr r11,r9`, never used) shows that the first test differs in structure.
- `fn_800C13C0` (458 instructions): 3 instructions. Retail loads the friction of the material into f0, compares it and copies it to f1; ours loads
  f1 directly. Tried: about 40 spellings of the choice (ternary, `if`/`else`, early return in an inline function, a named local, the product in both arms). Best idea: the value
  is used by something else after the choice, so that it needs its own register.
- Promotion: the unit must own its constants (`.rodata`, about 0x8026756C to 0x80267738) in `splits.txt`.

## Sources

- `analysis-notes/sessions/2026-12-24-agent-guide.md` (method)
