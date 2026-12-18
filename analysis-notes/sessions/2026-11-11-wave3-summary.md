# Matching Wave 3 summary — 2026-11-11

Five token-limited agents worked 30 units in isolated worktrees, excluding the
redundant-`mr` class. Base commit `00bc70b`; integration commit `cd610ae`.

## Result

| Metric | Wave 3 start | Wave 3 end |
| --- | ---: | ---: |
| Complete units | 1,124 | **1,138** |
| Matched functions | 1,690 | **1,704** |
| Matched code bytes | 134,428 | **136,152** |
| Matched code | 5.51% | **5.58%** |
| Byte-complete code | 98,876 | **100,600** |

Fourteen units and fourteen functions were recovered. The retail DOL SHA-1
verifies.

| Batch | Matched | Units |
| --- | ---: | --- |
| W3-A | 5 | `fn_80160020`, `fn_80195f0c`, `fn_80196258`, `fn_8019635c`, `fn_80196458` |
| W3-B | 2 | `fn_801966b8`, `fn_801951d8` |
| W3-C | 2 | `fn_8019d450`, `fn_801b4944` |
| W3-D | 0 | — |
| W3-E | 5 | `actor_health_info`, `actor_physics_floating`, `actor_associates`, `actor_draw_info`, `actor_gravity` |

## Effective levers

- Store order and float-array indexing for the small actor helpers.
- Passing a `Vec3` by value for `fn_801966b8`.
- Loop induction and operand order for `fn_8019d450`.
- Vtable-base register shape for `fn_801b4944`.
- `volatile int dummy[2]` and constructor return value for `actor_gravity`.

## Symbol work

Five actor placeholders were renamed to compiler spellings, preserving every
address:

- `fn_800D6A44` → `AddHealthInfo__6CActor`
- `fn_800D6998` → `AddFloatingPhysics__6CActor`
- `AddAssociates__6CActorFv` → `AddAssociates__6CActor`
- `fn_800D69E8` → `AddDrawInfo__6CActor`
- `fn_800D6B38` → `SetGravityEffect__6CActorf`

Call sites in `fn_80194758.cpp`, `fn_80197548.cpp`, and `fn_801b4090.cpp`
were updated to the new names; the linked DOL is unchanged.

## Blocked

- Schedule/operand ties: `fn_801ade40`, `fn_8019b7d4`, `fn_801a7d10`,
  `fn_80195d9c`, `fn_801b49c8`, `fn_8019ec60`, `fn_801ab47c`.
- Register/alloc matrix: `fn_801b1c18`.
- Bool materialization: `fn_8019cd28`.
- Renamed partial units: `bosses_cnormalyabu1`, `chudlinkevent_apply`,
  `text_iterator_cause`, `cspawnonlevelreloadlinkevent_apply`,
  `fn_8016062c`, `conditionistrue_...` remain blocked on allocation or
  scheduling differences, not symbols.

## Wave 4 recommendation

1. Continue the leaf-unit queue, prioritizing near-matches at ≥80% and units
   with known symbol-only differences.
2. Keep the redundant-`mr` class excluded.
3. Timebox scheduler/allocation ties; many are one- or two-instruction
   differences that do not justify a full agent batch.
4. Use the `.rodata` split technique and `--allow-section-symbols` for
   constant-pool blockers.
5. Keep the shared verifier, brief, worktree setup, and seeded partials; they
   held token use down across three waves.
