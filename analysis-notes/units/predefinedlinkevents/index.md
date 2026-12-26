# PredefinedLinkEvents (plan)

- **Now:** `link_events_front` (10 functions), `scene_particles_link_events_suite` (44), `link_events_tail` (92), `link_events_part2` (162); 0x800614B8-0x800708D8, `.rodata` 0x8025D470-0x8026073C
- **Goal:** one file, as in the PS2 build, on the real classes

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
