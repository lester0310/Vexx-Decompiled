---
unit: game/AudioInstance
symbol: AudioInstance (35 functions)
status: open
score: 13/35
updated: 2026-12-23
levers: []
---

# AudioInstance

## Summary

Acclaim `AAA_Lib\AudioInstance.cpp` (Quagmire engine). 35 functions, 7,929 instructions, text 0x8013B9A8-0x8014358C. It was `Matching` only through a
top-level asm block, demoted on 2026-12-17. The source was started again on 2026-12-23 on the classes of `src/game/audio_driver.hpp`, which the six matched
audio units share. 13 functions are done; the unit stays `NonMatching` until all 35 are.

Names and signatures are in the unstripped PS2 build (`tools/names/ps2_disasm.py`). No other project has decompiled this library.

## Open functions

| Group | Functions (instructions) |
|---|---|
| Playback (3,693) | `Play` 194, `StartPlayback` 1010, `PausePlayback` 134, `ResumePlayback` 124, `StopPlayback` 202, `PurgePlaybackStatus` 193, `UpdateInstancePlayStatus` 1688, `PlayQueuedInstance` 148 |
| Setup, values, variations (3,663) | constructor 161, `Destroy` 235, `QueueInstance` 968, `PostLoadOperations` 391, `SetModulatorValue` 205, `SetVariance` 300, `GetModulatorValue` 112, `Restore3DDefaultModulatorValue` 206, `RestoreDefaultModulatorValue` 319, `Set3DParameterModulatorValue` 220, `FillEligibleList` 117, `FillPlayingList` 178, `ResetListContentsBasedOnVariance` 146, `fn_80143180` 105 |

## What is known

- **Flag:** `-mps-float`. Six functions save float registers. `SetModulatorValue` leaves 8 bytes of its frame unused (`stmw r25,20(r1)`), as the flag does.
- **Offset 72 has two uses.** For a list it is the loaded table (`table`): the variances (`VARIANCE_IDVAL`), then the items. An item is an instance pointer
  and one value for each variance. Types 129, 130 and 135 have one more number. For a stream of a sequence it is the list that owns it (`list`).
- **Values:** offsets 24, 36 and 44 are volume, pan and pitch as set; 32, 40 and 48 include the default of the object. The parameters 7, 8, 9, 11 and 12 are the
  floats at 92, 96, 100, 52 and 56. Their meaning is not known yet (11 and 12 are read when a sound starts and stops: perhaps fades).
- **Names:** `symbols.txt` had `RestoreDefaultModulatorValue` on 0x80141A50, which only sets the 3D parameters. The PS2 order and sizes, and the calls in
  `audio_platform` (parameter 13 = all for one, 7 = all 3D parameters for the other) show that it is `Restore3DDefaultModulatorValue`. The other one is 0x80141D88.
  `fn_80141890` is `GetModulatorValue`, `fn_80143370` is `RampModulatorValue`. `fn_80143180` fills 12 bytes for a caller and has no PS2 counterpart.
- **Constants:** the pool is about 0x802723C8-0x802724A0, and the text of the next file starts at 0x802724A0. The two `x_debug.hpp` strings from 0x80272380 come before it.
- **Checking:** `verify_unit.py` needs all 35 functions. Until then use `python3 tools/diff/range_check.py AudioInstance src/game/AudioInstance.cpp`.
- The names of members, parameters and enum values are descriptive guesses. A change of `audio_driver.hpp` needs a new check of the six matched units.

## Attempts

- 2026-12-17: Demoted from asm-backed `Matching`. Progress cost: matched code
  16.89% → about 15.59% of the DOL; game category 17.42% → about 16.08%.
- 2026-12-23: removed the unit's `.data` claim (0x802A4A20-0x802A678C) from `splits.txt`; the source is unchanged. Data follows the order of the code, and this
  range holds the variables of many other files, from `deity` to `audio_spu_memory`. The retail code of this unit reads only `_g_GameAllocator` and
  `DriverPointer__11AudioDriver` there, and neither place fits this file. With the claim, dtk reports a cyclic link order when `machine_connection` owns its
  two flags. The variables at the top of `AudioInstance.cpp` belong to other files and should go when the unit is worked on.
- 2026-12-23: new source and corrected header; the old draft and `AudioInstance.hpp` are removed. The 13 functions under 100 instructions: `range_check.py` →
  EXACT 12, CONST 1 (`RampModulatorValue`, only the place of its constants), FAIL 0. The six matched audio units have the same code as before, 156/156. DOL SHA-1 OK.

## Sources

