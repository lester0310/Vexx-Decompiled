---
unit: game/PlayerObject
symbol: CPlayerObject
status: matched
score: 572/572
updated: 2026-12-25
levers: [label-versus-literal, first-use-order-of-static-const, one-pass-block]
---

# PlayerObject

## Summary

The player, as one source file like in the original: 0x80167614-0x80199674, 569 functions of the source (572 symbols with the ones that the compiler makes). It replaces 559 units.
`player_object_constants.cpp` holds the constants 0x8027CC30-0x8027CFC8. 

The notes of the old units stay in their own folders (`units/fn_8016...` to `units/fn_80199...`, `units/player_*`).

## How the file is built

- Flags: `-mps-float` for the whole file, as retail, and `-DMATCHING_BUILD` for the stand-in block in `HandleFootSphereCollision`.
- The small functions after the static initializer are `inline` members that the compiler emits late (`#pragma implementation`). It needs no `-finline-functions`.
- Their constants come after the point where the compiler can own `.rodata`, so they stand in the data unit and the functions read them by label. This is the weak part of the file: a port should write the
  numbers there instead. Each label has its value in a comment.
- `config.yml` has four relocations that dtk does not find by itself (`lis rN,-32728` in `FootTrackingBoneCallBack` and `HandlePlayedSound`).
- `lbl_8031E4B0` is one object. 0x8031E5A8 and 0x8031E630 are places in it, not symbols: the static initializer computes them from the start.

## Attempts

- 2026-12-25: joined. `verify_unit.py` 572/572, `main.dol` identical, 0 asm instructions, all tests. 48 of the 56 raw offsets that the lint reported are now members or method calls. `UpdateHeadTracking` became
  exact in its natural form (`DetailsOf(this) && HasFlags(DetailsOf(this), 8) && ...`).
- 2026-12-26: The compiler writes the method table of CPlayerObject (0x802B4220, 808 bytes, unit PlayerObject_table). Only declarations changed: the class pragma in player.hpp, LoadGeometry in slot 45, and #pragma implementation. .text, .rodata and .data keep their sizes and all functions stay exact.

## Exceptions

Three were approved before and moved here with their code: the stand-in block of `HandleFootSphereCollision`, `phase` in `fn_80180660`, `unusedCollision` in `fn_80187A78` (see `AGENTS.md`). New, by delegated decision:

**`do { } while (0)` in `UpdateAirControlLockout` (0x80193624) and `AttemptToHandleFlareKick` (0x80197920)**

1. *Levers tested.* `UpdateAirControlLockout`: about 900 forms (literals, labels, references, order of locals, early return or nesting, inline helpers). The best without the block differs in 7 of 36 (`f12` and `f13`
   change places). A form with literals gives the code without the block, but puts the constants in the wrong place. `AttemptToHandleFlareKick`: about 20 forms, the best differs in 2 of 24 (order of the first two).
2. *Earlier approvals.* `GC_VRAM` (`fn_8000CB58`, two blocks, 2026-12-22), the same kind and the same effect. The unit `fn_80193624` had such a block before the join, without a record; this entry corrects that.
3. *What it does.* The first counts down the time in which the player cannot steer in the air; the second starts the flare kick. The block runs once and changes nothing. That a macro stood there is a guess.
   A port can drop both.

## Open

- Two places still use the method table by hand, because the plain call differs: `HandleNudge` (one call for two modes) and `SetupPlayerShadowLightPosition`.
- `HandleFootSphereCollision` calls `CalculateUnitForwardAlongGround` through a declaration with a result. The method has none; with a result, `Initialize` differs in 2 of 641.
- Some method names of the source are plain C names or have an incomplete signature. They can go through `names.tsv` like those of `Sumo`.
- 2026-12-25 (from the join of `PlayerAttack`): 0x80167614 moved to `PlayerAttack.cpp`. It calls `fn_80166F18`, the static initializer of that file, so it is its last function; this file starts at 0x80167640.
  `player.hpp` takes `CRecentPlayerAttacks` and `CVexxFireBallMode` from `recent_player_attacks.hpp` now. Still 0 differences.
