---
unit: game/enemies_ctiktok
symbol: enemies_ctiktok
status: matched
score: 23/23
updated: 2026-12-24
levers: []
---

# enemies_ctiktok

## Summary

Shared creature code: choice of the next mode, turning, movement, sight, home range, and the touch of the player. The class is probably `CCreature` (INFERRED).
Types: `src/game/enemies_tiktok.hpp`. It has its own view of the virtual table, because `creature.hpp` declares some slots without the result that this unit uses.

## Attempts

- 2026-12-24: rewritten on `ActorBase` with `-mps-float`; 1 to 21 of 23. What the hard functions needed:
  - `fn_801C6DAC`, `fn_801C7148`: the result of `fn_800D2BEC` is a named `Vec3`, and the added height is a named local before it.
  - `fn_801C7148`, `fn_801C7CC8`: `Add` and `Subtract` read the three numbers of the offset first; the position, the push and the goal are named references.
  - `fn_801C7CC8`: `const float most = 0.99f` before the call that gives the reach.
  - `fn_801C7FD0`: the result is declared before the distance.
- 2026-12-24: `fn_801C84A0` (touch of the player) is 10 instructions from exact, all in the order of the last call `fn_8019945C(player, way * 6.0f, 0, 0.1f)`.
  Tried without effect: named push, named factor, `const float` time, scale functions with `Set` and with locals, an inline wrapper, `Vec3` by value, a result type.
- 2026-12-24: `fn_801C88B8` (collision with an actor, 727 instructions) has the right length; 21 instructions differ, only in registers and order:
  the copy of `contact->motion` (0x20C) and the first `SlowAlong` (0x848, `r10`/`r11`/`r9`). Tried without effect: a named step, `const float` factor,
  the factor as a parameter, a reflection function, a constructor call for the copy, other places for the named normal.
- 2026-12-24 (integration): split by constant runs into `enemies_creature_mode_choice`, `_turning`, `_movement`, `_head_bounce` (21 functions, all gates
  passed, `main.dol` SHA-1 OK) and `enemies_creature_contact` (open: `fn_801C84A0`, `fn_801C88B8`). Shared helpers are in `src/game/enemies_tiktok.hpp`.
- 2026-12-24: **23 of 23 functions exact.**
  - `fn_801C84A0`: `const float speed = 6.0f, time = 0.1f;` before the `if` that guards the call. The address of 0.1 is then not in the block when it is scheduled.
  - `fn_801C88B8`: `const float kept = 0.3f;` before the two `SlowAlong` calls (parameter), and `const Vec3& normal = contact->normal;` after the copy of the motion.
  - The unit parts changed: `enemies_creature_touch` (head bounce and `fn_801C84A0`, matched) and `enemies_creature_contact` (`fn_801C88B8`, code exact, unit open).
    Its `double` -0.1 at 0x80284058 needs 8-byte alignment, which holds only for a section that starts at 0x80284020, and the section end is then padded to
    8 bytes, which moves the constants of `enemies_cghost` (0x8028406C). So 0x801C8368-0x801CC49C was one file. Join the three parts when `enemies_cghost` is done.
- 2026-12-24: done. `enemies_creature_touch` and `enemies_creature_contact` are now one matched unit together with the first functions of `enemies_cghost`
  (`enemies_creature_contact`, types in `src/game/enemies_contact.hpp`).
