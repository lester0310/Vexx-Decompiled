---
unit: game/camera
symbol: camera
status: matched
score: 14/14
updated: 2026-12-23
levers: []
---

# camera

## Summary

`CCamera`, 0x800DCD78-0x800DDBA4. All 14 functions match and the unit is promoted.

## Attempts

- 2026-12-23: disassembly read only, no code. Ready parts for the large functions: `InvertSRT` in `fn_8018d5ec.cpp`, `setEulerRotation` in `prop.cpp`,
  `Normalize` in `swoosh.cpp`. The `view` starts at offset 616, the shake offset is at 1056.
- 2026-12-23: written. `range_check.py`: all but `fn_800DCEDC` have retail's code. `Initialize` needs the options flag set before the setting is read.
  `fn_800DCEDC`: the frame and the inlined parts agree with the scope `{ angles; product; ... }` closed before `InvertSRT`, the Euler set-up without `Identity()`,
  and `Angles()` as an inline function with two returns. Left: 1480/1476 bytes. Retail passes the local matrix through a pointer (`mr r5,r30`) to the copy and to the product.
  Measured: `operator*` by value 1592; branches in the other order 1480; translation as `const vector3&` 1480 or 1484; `const matrix4& local` 1480 (fewest differences).
- 2026-12-23: promoted, 14/14, DOL SHA-1 OK. `fn_800DCEDC` took two steps. `matrix4::operator*=` as an inline member with a local product, and `if (parent == 0)` before it: 280/369.
  Then a named reference `const vector3& position = self->position;` whose X, Y, Z go by value to `SetTranslation`: 369/369. Without the name, 280; a `const vector3&` parameter gives at most 358.
  INFERRED: the unread constants at 0x80268750 and 0x8026875C (as in `deity`), and the member names.
