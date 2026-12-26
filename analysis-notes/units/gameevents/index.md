# GameEvents

- **Source:** `src/game/GameEvents.cpp`; the original file name, from the PS2 build. Classes in `src/game/game_events.hpp`.
- **Range:** 0x8016043C-0x80163ED4, 61 functions; `.rodata` 0x80275EE8-0x80276BB0 (3,272 bytes), `.data` 0x802A79F8-0x802A7A00, `.bss` 0x8031D094-0x8031D0BC
- **Status:** Matching, 61/61, without an exception
- **Older notes:** the folders of the old units, such as [`fn_801624f8`](../fn_801624f8/index.md), where they exist

## Attempts

- 2026-12-25: joined from 61 units (`fn_8016043c` to `fn_80163ea8`) by writing the file again on shared classes. 61 of 61 functions and every constant, text and table are exact.
  - The file holds the 17 link events of this game, all from `CLinkEvent`. The order is that of the PS2 file. The constructors and most `ParseProperty` are inline functions, which GCC writes behind the static initializer.
  - **Borders:** `CGameEvent::CreateLinkEvent` (0x801600E0) has its own copy of the `x_debug.hpp` texts, so it was another file. It stays the unit `cgameevent_createlinkevent`, now with the real classes, `new` and its own
    `.rodata` 0x80275E08-0x80275EE8 (215/215). The end is 0x80163ED4, not 0x80163DCC: `CVexxLevelEvent` and the startup function belong to the file.
  - Two old names were wrong: 0x8016169C is `DetermineNextOrPreviousAvailableWorld` and 0x80161888 is `FindHeart`. `CorrectWorldAndHeartCounters` and `SetGlobalFingerToSelectedHeartActor` are helpers that the compiler expanded in them.
  - `PutLevelsOnStandby` (0x80161C30) is INFERRED; the PS2 build does not have it. The names of the 17 destructors (0x8024FE48-0x80250378) follow from the method tables; those functions still have their `fn_` names.
  - In twelve `ParseProperty` the last call has no `return`, as in `GameCauses.cpp`: retail has one instruction more than with it.
  - `Apply` of the attack event tests `field20 >= 0` and then `field20 != -1`. Both tests are in retail; the second one is probably from an inline function.
  - `PlayerObject.cpp`: its first variable now has `__attribute__((aligned(8)))`, because the unit before it no longer fills `.data` up to 0x802A7A00. Without it `main.dol` differs.
  - Shared headers that came out of this: `property_parser.hpp`, `link_event.hpp`, `text_id.hpp`, `sound_info.hpp`, `color.hpp`, `history_item.hpp`.
  - Names: 14 rows in `names.tsv`, 13 in `data_names.tsv`.
