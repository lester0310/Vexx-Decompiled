---
unit: game/portal
symbol: CPortal, CPortalManager, CPortalManagerHelper
status: pending
score: 56/71
updated: 2026-12-23
levers: [pragma-implementation-inlines, real-constructors, front-back-accessors]
---

# portal

## Summary

Portal.cpp (0x800E25E4 - 0x800E80A4, 71 functions). 56 functions are equal by `range_check.py` (42 EXACT, 14 CONST),
6 are near, 9 are not written. The unit is NonMatching.

## Attempts

- 2026-12-23: first source. `range_check.py portal` → 42 EXACT, 14 CONST, 6 FAIL. `verify_unit.py game/portal --all` stops
  at "symbol count target=71 compiled=62", so it gives no score yet. No DOL check was run.
  - Functions from `fn_800E718C` on are `inline` after `#pragma implementation` and `#pragma interface`. This lets
    `fn_800E7198` (constructor) be inlined in `fn_800E7FCC` and also be emitted in retail order.
  - Real C++ constructors and destructors gave the store order; assignments in an inline helper did not (23/40 to 38/40 + CONST).
  - An empty `Allocator` needs `Allocator() {}`: without it the compiler stores a zero byte.
  - A base list needs a derived class with its own `~CNearbyActors() {}`. The base destructor call still gets 2, retail has 0.

## Blockers

- `fn_800E25E4` 97/98: the list destructor call has `li r4,2`, retail `li r4,0`.
- `fn_800E276C` 256/260 bytes: retail has a separate branch for each source of the name. `?:` and `if/else` gave the same code.
- `fn_800E2870` 79/97: 0.5 is loaded before the absolute value, retail loads it after. The sums of the bounds also swap registers.
  Measured: 4 locals in two orders (79), sums in the call (62), `?:` inside `IsWithin` (396/388 bytes).
- `fn_800E29F4` 1664/1656 bytes: first form, the difference was not analysed.
- `fn_800E3290` 45/59: only the store of `YResolution` is early. Seven orders of the last assignments measured (37 to 45).
- `fn_800E3998` 336/328 bytes: first forms only. The vector copies as floats need the copy constructor of `vector3`.
- Not written: `Render__7CPortalFR7CCamera`, `fn_800E56F4`, `InFrontOfPortal`, `fn_800E6308`, `UpdateNearbyActors`,
  `MoveActorThroughPortal`, `TriggerCausesDueToActorCrossing`, `fn_800E6AD8` (helper Render), `fn_800E6FFC` (RadixSort).
  Take `fn_800E6FFC`, `fn_800E6308` and `UpdateNearbyActors` first.
- `.rodata`: the strings "Portal closes while opening" and "Portal closes while waiting" have no code. They are arrays, as in `prop`.
  The order of `.rodata` is not checked.

## Sources

- `prop`, `level_tail` (layouts and idioms), `swoosh` (`#pragma implementation`).
