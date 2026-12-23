---
unit: game/fn_80166940
symbol: fn_80166940
status: matched (DOL gate pending)
score: 374/374
updated: 2026-12-23
levers: [mps-float, float-literals-own-rodata, vector3-constructors, reference-to-returned-aggregate, inline-setter-for-copy, array-reference, callee-return-type]
---

# fn_80166940 (`CVexxFireBallMode::LaunchFireBall`, PS2 name, high)

## Summary

Takes 25 power, looks for the best target within 40 units, creates the "Fireball" actor, aims it (at the target, or
10 units ahead of the player) and spawns it from the player's hand. Matched with `-mps-float`.

## Attempts

- 2026-12-21: logic recovered in a draft; repo source not changed. The draft ([source](2026-12-21-draft.md), superseded)
  compiled to 377 instructions against 374 and had a 4248-byte frame against 4232.
- 2026-12-23: matched from the draft. `verify_unit.py game/fn_80166940 --all` → `OK fn_80166940 374/374`; `asmcheck.py` → 0;
  `lint_fakes.py` → 0 blocking; `.rodata` equal to the retail object (0x34 bytes). The full DOL gate was **not** run here. Steps:
  - `vector3` with constructors and `operator*`, and the `bbox`/`FixedVector` types of `camera_behavior_follow`:
    377 → 372 instructions, frame right (4232).
  - Target choice as `if (best) / else if (recent) / else 0` directly on the members, not in a `Target()` method.
  - `const vector3& forward/right`, a local reference to the actor array, and `SetAimPoint(const vector3&)`:
    374 instructions, 372/374 exact.
  - `SpawnActor__6CLevelFP6CActorP6CActor` declared `int` instead of `void` (as in `setup_13cplayerobjectfv`): 374/374.
  - The "no target" distance is `9999999.0f` (0x4B18967F), not `10000000.0f`.
- 2026-12-23, each lever removed alone from the exact source:

  | Removed | Result |
  |---|---|
  | local `ActorArray& actors` (pass `space.actors`) | 330/374 |
  | `SetAimPoint(aim)` (assign `m_aimPoint = aim`) | 376 instructions, 29 differ |
  | references for `forward`/`right` (plain values) | 373 instructions, 36 differ |
  | `int` return of `SpawnActor` | 372/374 |

## Config changes

- `splits.txt`: the unit owns `.rodata` 0x80276FF4-0x80277028.
- `symbols.txt`: `lbl_80277024` was 0x2C bytes and covered two objects. It is now the 4-byte float 0.25 and
  `lbl_80277028` is the 0x28-byte string "Blocking on an async load for CRC=%x.\n". No split unit in `src/` refers to the string.

## New levers

1. **Result of a function that returns `vector3` is read through a saved register** (`addi r31,r1,N` before the call, later
   `0(r31)`, `4(r31)`, `8(r31)`), ours has an extra `mr` or reads `N(r1)`. Mechanism: the original binds the returned temporary to a
   reference, so its address is a variable. Template: `const vector3& forward = ForwardInWorld(actor);`.
   Measured: 373 instructions with 36 different → exact.
2. **A local object's member is read as `4(rN)` after a call, ours reads `N(r1)`.** Mechanism: an inline function that gets
   `space.actors` as a reference argument has the frame address substituted into it. A named reference is a real register, and CSE
   merges it with the constructor's `this`. Template: `ActorArray& actors = space.actors; Search(actors);`. Measured: 330 → 374.
3. **The reverse: after a branch join a vector is read as `N(r1)`, `N+4(r1)`, `N+8(r1)`, ours keeps its address in a register
   (`mr r31,r9` in both arms).** Mechanism: the copy is in an inline setter, where the address of the argument is substituted.
   Template: `void SetAimPoint(const vector3& p) { m_aimPoint = p; }`. Measured: 376 instructions with 29 different → exact.

## Blockers

- None. The DOL gate must still pass before the promotion is final.

## Sources

- PS2 build: `LaunchFireBall__17CVexxFireBallModeFv` (0x15A150) for the target choice, the array reference and the search policy.
- `src/game/camera_behavior_follow.cpp` (types), `src/game/setup_13cplayerobjectfv.cpp` (`SpawnActor` return type).
