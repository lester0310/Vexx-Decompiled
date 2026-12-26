# PredefinedLinkEvents

- **State:** one file since 2026-12-26, 308/308 exact; 0x800614B8-0x800708D8, `.rodata` 0x8025D470-0x80260750, `.bss` 0x803078F4 (8 bytes)
- **Form:** plain texts, the property tables are static members, and every inline function stands where its first text is in `.rodata` (`runs/joins-tools/ple_natural.py`)

## How to do it

1. A header `predefined_link_events.hpp` with all event classes as real classes (base: `CLinkEvent` of `link_event.hpp`). The names are in the symbols: `CTimerLinkEvent`, `CLinkEventToPlaySound`, ... The members are in
   the `struct C...LinkEvent` of the four files, with their offsets.
2. File by file: `extern "C" void Apply__21CLinkEventToPlaySoundCFP6CActorP6CActorP6CActor(self, ...)` becomes `void CLinkEventToPlaySound::Apply(...) const`; `runs/joins-tools/autopair.py` makes the name pairs.
3. The views of an actor (`CauseTarget`, `LinkCarrier`, `LinkMatrix`, `LinkParticle`) become `CActor` (`actor.hpp`), `CLevel` (`level.hpp`), `CParticle` (`particle_types.hpp`), `CSoundInfo` (`sound_info.hpp`). Calls such as
   `target->SoundPosition` are virtual functions with other names in `actor.hpp`: `CanPlaySound` is `ShouldPlaySound` (82), `SoundPlayed` is `HandlePlayedSound` (83), `SoundPosition` is
   `GetInformationAboutSoundToBePlayed` (84), `ResetMode` is `Reset` (66), `Carrier()` is `m_associates->m_carrier`.
4. Join with `runs/joins-tools/joinmany.py PredefinedLinkEvents ...` when all four use the same headers. The constants of all parts stand in `link_events_front.cpp` in the order of retail; keep that order.

## Attempts

- 2026-12-26: read `link_events_front`; it is plain code already, only its types are its own. Nothing changed yet.
- 2026-12-26: `link_events_front` is on real classes, 10/10 exact, `main.dol` equal. Findings: the slot after "no new mode" is `PlayAnyModeAnimation` (85), not `Reset`; `LinkCarrier` was `CGroundInfo`; the channel of a connection is
  `m_formula.m_channel` (52 in the formula); `CountersOf` must read `m_counters` directly (through `Counters()` 9 instructions differ). Two functions had a name of the wrong function: `RemoveChannelConnections(...)` at 0x80063530 is
  `CLinkEventToDisconnectChannels::Apply`.
- 2026-12-26: `scene_particles_link_events_suite` is on real classes, 44/44 exact, `main.dol` equal. All 71 event classes stand in `predefined_link_events.hpp` (made by `runs/joins-tools/ple_header.py` from the property tables; every offset was
  checked by the compiler), the forms of the other classes in `predefined_link_events_parts.hpp`. Findings: tests of texts are `string::empty()` (a `bool`; `length() == 0` differs in `CLinkEventToFinger::Apply`); an owner's `Get() == 0` in a
  `bool` helper; `iterator it = list.begin()` with its declaration. Original bug: `CLinkEventToChangeHistoryItem::Apply(CParticle*)` (0x8006697C) passes an `x_std::string` object to `%s`; it works because the object is only the pointer.
- 2026-12-26: `link_events_tail` (92/92) and `link_events_part2` (162/162) are on the same classes, `main.dol` equal. Constructors are plain C++ now (the compiler makes the strings and the method table). `CLinkEventToSpawnActor` clears its
  vectors with `x = y = z = 0` in one function, not through a value argument. `RemoveMemoryUnitCallbacks` compares a level, not an event.
- 2026-12-26: joined with `runs/joins-tools/ple_join.py`. `.text` and `.rodata` had the size of retail at once, except for texts that the compiler copied (known value, used in a function: second name with `__asm__`). `"<finger>"` and the degrees
  factor are `static const` values of the file (the compiler puts them last). `m_TotalSoundEvents` is a `CActor::CTotalCount`; its constructor gives fn_8006AFA8 and fn_800708AC.
- 2026-12-26: labels gone. The texts of an inline function are written when the compiler reads it, its code and its numbers at the end of the file. So each of the 189 inline functions went to the place of its first new text, and `.rodata` came out
  equal, word by word. The three warnings about radii stand before the text "Camera": the check was a function of its own (`RadiiAreInOrder`, INFERRED). Structs with inline methods must stand before the pragma.
