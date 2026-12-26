---
unit: game/machine_connection
symbol: fn_80102664
status: matched
score: 21/21
updated: 2026-12-23
---

# machine_connection

## Summary

The machine parts: one actor drives another. `CMachinePartFormula` computes a value from input channels of an actor (position, angle, speed, fog,
sound and so on) and gives it to an output channel of another actor. `CMachineConnection` joins two actors: by a formula, by a weld, or by a rod
between two wheels or a wheel and a piston. Built with `-mps-float`. Text 0x80102664-0x8010E164, .rodata 0x8026C390-0x8026C8E8, .data
0x802A6380-0x802A6388. It was the last part of `collision_channels_actor_physics_suite`, whose placeholder source is removed.

## Attempts

- 2026-12-23: input channels, formula and connections (16 functions). Details: [input half](2026-12-23-input.md).
- 2026-12-23: output channels (5 functions). Details: [output half](2026-12-23-output.md).
- 2026-12-23: both halves joined into one source and split. `verify_unit.py` → 21/21, 0 asm instructions, DOL SHA-1 OK.

## Split and data

- Two relocations are in `config/GJXP51/config.yml` by hand (0x80102DD0 and 0x80104A74): the `lfs` is in code that another case shares, so dtk does not
  pair it with its `lis`.
- The unit has doubles, so its `.rodata` starts on a multiple of 8. The float 0.0 at 0x8026C390 is therefore in this unit (`lbl_8026C390`). No code reads it.
  `extern const` for the first constant is not a way out here: the constructor 80102664 then loses its saved float register (216 bytes, not 220).
- Constants that no code reads: `lbl_8026C390`, and the string and 15 floats at the end (0x8026C884-0x8026C8E8). They are taken as the constants of functions
  that the original linker removed, as in `camera_behavior` and `actor_type_list`. Their values are from retail; who used them is a guess.
- `lbl_8026C398` is 16 zero bytes that no code reads: an empty property table. `path_followers` has one of the same form (`lbl_8026CAF8`), which is
  read there. That it belongs to `CMachineConnection` follows only from its place between the two constructors.
- `s_isAngle` (`lbl_8026C3AC`, 69 ints) tells which output channels are angles. `channel_change_behaviour` reads it.
- The two "has warned" flags need `= 0`: without it the compiler puts them in `.bss`, and retail has them in `.data`.
- `AudioInstance` claimed `.data` 0x802A4A20-0x802A678C, which includes the two flags. The claim is removed, see [its note](../audioinstance/index.md).

## Guesses

The names of channels, members and helpers describe what the code does. They are not from the original, except the property names in the table.

## Observed in the original code

`AddToChannel` changes the volume, not the pitch, for the two pitch channels. The source keeps this.

The source file was `machine_connection.cpp` until 2026-12-26; it is `MachineConnection.cpp` now.
