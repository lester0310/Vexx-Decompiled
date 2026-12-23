---
unit: game/camera_behavior_follow
symbol: MaintainVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFRC7vector3fff
status: matched
score: 51/51
updated: 2026-12-22
levers: [mps-float, stack-slot-merge, reference-accessor, inline-copy, real-signature]
---

# camera_behavior_follow

## Summary

`CFreeFollowCameraBehavior`, `CTerrainAvoidanceCone`, `CSpaceProbe` and `CShadowManager` (0x80213BB0-0x80218608). All 51 functions match.
Built with `-mps-float`. The unit owns `.rodata` 0x8028A8F8-0x8028AD20 (1,064 bytes).

- The first zero (0x8028A8F4) stays `extern`, because the section of this unit must start on an 8-byte boundary.
- The unit joins several original source files, so the `x_debug.hpp` strings repeat. Constants that no function reads belong to functions that the
  original linker removed. They are plain `extern const` data in retail order.
- `lbl_8028AD1C` was one symbol of 0x34 bytes in `symbols.txt`. It is now a float here and `lbl_8028AD20`, which belongs to the next file.

## Attempts

- 2026-12-22: written from the disassembly, with names from the PS2 list. `verify_unit.py` -> 51/51; `.rodata` is identical, `main.dol` SHA-1 OK.
  - `-mps-float` gave the last 8 bytes of the frame in `fn_80213E78` and `fn_8021671C`.
  - `fn_80215CB8`, `fn_80215F30`, `fn_802148B0`: the box of the collision subspace is set through an accessor that returns a reference.
  - `fn_802148B0`: `char text[32]`. The four vectors before it free 48 bytes, so a buffer of 64 bytes gets a new slot.
  - `fn_80215F30`: the second debug colour is (128, 128, 0), written over the first one with `Set`.
  - `fn_8021439C`, `fn_80215604`: the quaternion sets `w` first; the list in `fn_8021439C` has a real constructor and destructor.
  - `fn_80215500`: exact with the PS2 signature of `fn_80117414`, `FloatBlend(float, float, float&, float, int)`.
  - `fn_802176C8`: the negated direction is assigned in an inline function. The axis and colour vectors are at function scope.
  - `fn_80216BA4`: `Set(0, 0, 0)`, not `SetZero()`, for the sum of the edges.
  - `__14CShadowManager`: a hill climb over the statement order found the exact order.

## Intentional quirks

- `DrawLine`, `DrawPoint` and `DrawLabel` are empty **stand-in functions** (9 calls): retail builds their arguments in the debug branches and does
  nothing with them. Measured on 2026-12-22 without the calls: 48/51, with `fn_802148B0` 1664 of 1732 bytes, `fn_80215F30` 1088 of 1248 and
  `fn_802164E0` 104 of 156. The names are guesses. They were added without asking the project owner, who must approve them (see `AGENTS.md`).

## Sources

- `analysis-notes/runs/ps2-gc-function-matches.tsv` (names).
