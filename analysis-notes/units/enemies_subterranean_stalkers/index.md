---
unit: game/enemies_subterranean_stalkers
symbol: enemies_subterranean_stalkers
status: matched
score: 125/125
updated: 2026-12-24
levers: []
---

# enemies_subterranean_stalkers

## Summary

Code of three enemies: the minion, which fights with a weapon (`enemies_minion_*`), one that turns its head to its target (`enemies_looker_*`), and one that hides
until the player comes near (`enemies_hider_*`). Split into nine units that own their constants. Shared classes: `src/game/enemies_stalkers.hpp`.
The names "looker" and "hider" are INFERRED; "Minion" and "Hide" are texts of the game.

## Attempts

- 2026-12-24: rewritten on `creature.hpp` with `-mps-float`; 98 to 125 of 125. What the hard functions needed:
  - `fn_801DD6F4`, `fn_801DEBBC` (2.4 KB each): bone callbacks that turn a head. They are variants of `fn_801B8FD4` (Yabu), with the same matrix functions.
    The absolute value in `InvertSRT` must be an inline function; written out as `?:` it costs 7 instructions.
  - `fn_801DD5FC`, `fn_801DFF20`: the constructor must be an inline function, with the angle limits as named locals and the four times set by an inline function.
  - `fn_801DC910`: `speedScale` is set before `speedRate`.
  - `fn_801DC5F0`, `fn_801DF65C`: the way to the player is declared before the `Collision`.
  - `fn_801DE3D4`: `fn_801C6DAC` returns a value.
- 2026-12-24: 6.0 at 0x80286058 stays external: a text of another file follows directly after it, and our object ends on a multiple of 8.
