---
unit: game/fn_80170988
symbol: fn_80170988
status: matched
score: 254/254
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, shared-vector-inlines]
---

# fn_80170988

## Attempts

- 2026-12-21: matched 254/254. PS2 name (medium): `CPlayerObject::PoleDownAdvance`.
  - Vector work goes through the shared inlines (`-=`, `SetLength`) and functions that
    return `vector3` by value.
  - The turn speed is the data global `lbl_802A7B04` times pi/180, not a literal 360.
  - `-mps-float`, literals, own `.rodata` `0x8027A294..0x8027A2B4`.

## Blockers

- None (resolved 2026-12-21).
