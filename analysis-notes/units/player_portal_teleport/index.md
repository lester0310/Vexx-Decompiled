---
unit: player_portal_teleport
status: matched
score: 1/1
updated: 2026-12-24
---

# player_portal_teleport

`CPlayerObject::Initialize` (0x80182988): sets every member of a new player to its first value. The unit name is historical and wrong.
Owns `.rodata` 0x8027C01C-0x8027C138. Four references (0x8027C0A8, 0x8027C0AC) are added in `config.yml`: dtk could not pair them, because the
compiler keeps the high halves in LR and CTR.

## Attempts

- 2026-12-24: 1/1, promoted, 636/641 instructions on the first draft. What it took: the joystick is a member of a sub-object at 1328 (its address is
  computed and kept); a third, unused `CJoystick(number)` in each branch (two extra stores, 16 frame bytes); `field2352 = 1.0f` stored twice; the
  swing's `x` stored a second time after `used`; and `void` as the return type of `fn_8016A2E8`. The repeated stores and all member names are INFERRED.
