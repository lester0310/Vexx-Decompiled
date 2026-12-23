# scene_materials_navigation_suite, front range 0x8006C578-0x80070C98 (2026-12-23)

Scores are from `rangecheck.py` (night-run scratch tool, rules of `verify_unit.py`), run on the committed source. `verify_unit.py`, `asmcheck.py`
and the DOL gate were not run. Nothing is split or promoted: the suite source, `configure.py` and `splits.txt` are unchanged.

| Source | Range | Exact | Const | Total | State |
|---|---|---|---|---|---|
| `src/game/link_events_part2.cpp` | 0x8006C578-0x800708D8 | 130 | 0 | 162 | 32 open, see below |
| `cambientvolumemanager.cpp` (not written) | 0x800708D8-0x80070C98 | 0 | 0 | 11 | not started |

Types: `src/game/materials_links_types.hpp`. Field names follow the property tables in `.rodata`; class names are the PS2 suggestions.
Symbol renames: `link_events_part2.o` in `tools/sym_fixups.json`.

- `link_events_part2` continues the original file that starts in `scene_particles_link_events_suite.cpp`: `fn_800708AC` runs the static
  initializer `fn_8006AFA8`, which is in that suite. Floats and tables are `extern const`, so the file owns no `.rodata`.
- PS2 order corrects the match list: `fn_8006D0D0` is ParseProperty of ConnectChannels, `fn_8006D140`/`fn_8006D188` are DisconnectChannels,
  `fn_8006D1F8`/`fn_8006D254` Attach, `fn_8006D2F8`/`fn_8006D350` ChangeChannel, `fn_8006D3C0`/`fn_8006D458` SpawnActor, `fn_80070604`
  MorphExpression, `fn_80070698` CTextLinkEvent. `ExistingFullScreenEffect` in `symbols.txt` is Apply of GotoAnimationFrame.
- `CFollowingParticlesLinkEvent` (`fn_800707DC`) is an invented name: the PS2 build has no such class.

## What helped

- ParseProperty with `return 1; return base;` compiles to 88 of 92 bytes. `int result;` with if/else is also 88. `int result = 0;` with if/else
  is exact. This and the symbol fix `Level__9CParticle` (no `Fv`) took the file from 93 to 130.

## Open functions, from the diffs. The ideas are untested.

| Function | Score | Difference and idea |
|---|---|---|
| `fn_8006C578`, `fn_8006CB84`, `fn_8006FD0C` | 23/27, 18/22, 22/24 | `addi r3` too early; assign `m_EmptyData` directly, not through the inline `Construct()` |
| `fn_8006C758`, `fn_8006C918`, `fn_8006D510`, `fn_8006D610`, `fn_8006DAD4`, `fn_8006EE1C` | 19/21, 27/31, 17/19, 26/28, 23/25, 18/20 | store order; replace the chained `a = b = x` with separate statements in field order |
| `fn_8006D1F8`, `fn_8006D3C0`, `fn_8006DCB4`, `fn_8006E560`, `fn_8006FB34` | 20/23, 15/38, 29/32, 20/22, 18/23 | store order; permute the statements |
| `fn_8006D188`, `fn_8006EFC0`, `fn_8006D254`, `fn_8006CCA4`, `fn_8006CABC` | 23/28, 23/28, 30/41, 104/108 B, 192/200 B | one `int result = 0`, with `result = 1` before the other work of the branch |
| `fn_8006CBDC`, `fn_8006CEF0` | 168/200 B, 144/160 B | retail builds a bool first; inline `IsModeLocked()` and flag-test helpers that return `bool` |
| `fn_8006D700`, `fn_8006DBB8`, `fn_8006DD98` | 164/160 B, 164/160 B, 26/34 | position copy goes straight to the frame; pass a by-value `Position()` to a `const&` parameter |
| `fn_8006DEC4` | 256/252 B | `&message` is kept in r29; use a local string with a real constructor and destructor |
| `fn_8006E470` | 156/148 B | read `_g_Game` into a local before the switch |
| `fn_8006E7A8` | 45/49 | `message = data; if (length == 0) message = 0;` |
| `fn_8006F400` | 208/204 B | `actor` is reloaded; build the behaviour in a local before `AddBehaviour` |
| `CWidgetSubstitutionLinkEvent::Apply` | 300/304 B | compare operands swapped; copy through an inline helper that takes `const CTextSubstitution&` |
| `fn_80070488` | 63/72 | range test was merged to unsigned; nest `>= 0` and `<= 5` |
| `fn_80070604` | 120/148 B | the first expression stores are dropped; use an inline constructor that stores through `this` |
| `fn_8006C7AC` | 276/272 B | case 0 loads both limits before it stores them, case 1 does not; no clear idea yet |

Next step: apply these ideas, write `cambientvolumemanager.cpp`, then split `link_events_part2` off the front of the suite when it is 162/162.

## New levers

- Symptom: a `if (A) return 1; return B();` function is 4 bytes short and lacks `beq; li r3,1; b`. Template:
  `int result = 0; if (A) result = 1; else result = B(); return result;`. Measured: 88/92 bytes before, 23/23 words after, on the 34 plain
  ParseProperty functions here. The previous suite already uses this form.
