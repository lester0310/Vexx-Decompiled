# Matching Wave 16 (final leaf wave) — 2026-11-11

Last leaf wave. Base commit `b2ea2d9` era, after the class-5 pipeline landed.

## Result

| Metric | Wave 16 start | Wave 16 end |
| --- | ---: | ---: |
| Complete units | 1,219 | **1,222** |
| Matched functions | 1,786 | **1,789** |
| Matched code bytes | 148,840 | **149,656** |
| Matched code | 6.10% | **6.13%** |
| Byte-complete code | 113,288 | **114,104** |

Three units recovered (12%).

| Batch | Matched | Units |
| --- | ---: | --- |
| W16-A | 0 | — |
| W16-B | 1 | `fn_80172b90` |
| W16-C | 1 | `fn_8016ee08` |
| W16-D | 0 | — |
| W16-E | 1 | `player_carry_drop` |

## `player_carry_drop` recovered correctly

The retry used the method requested: `actor_list.hpp` untouched, iterator
operators declared locally inside the unit's `.cpp`, retail call targets mapped
through `tools/sym_fixups.json` (`safe_begin` → `begin__CQ25x_stdt4list...`,
`safe_end` → `end__...`). It now matches 62/62 and links.

## Blocker distribution (23 units)

| Class | Count |
| --- | ---: |
| Register matrix / store order / block placement | 12 |
| Frame size | 8 |
| Bool materialisation | 2 |
| Structural (dynamic_cast shape, divide idiom, constructor ordering) | 4 |

Four were genuine source-shape problems rather than closed classes and are worth
keeping in the backlog: `fn_80161d70` (inline `dynamic_cast`), `fn_8019c2ac`
(divide-by-6 idiom + per-iteration reload), `player_portal_enter` (vector-copy
coalescing), `fn_801bc018` (constructor/vtable ordering).

## Leaf phase closed

Waves 9–16 yields: 30%, 17%, 27%, 17%, 20%, 17%, 7%, 12%.
The `<= 300 B` pool is now empty; the remaining 657 `NonMatching` units are
larger stubs, multi-function units, or blocked on sight.

Next: **Option C** — formalise the functionally complete but toolchain-blocked
units under `NonMatching` with exact blocker annotations.
