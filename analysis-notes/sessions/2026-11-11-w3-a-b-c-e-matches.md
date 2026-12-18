# W3-A/B/C/E matches

- Date: 2026-11-11
- Units: fourteen small functions across four batches

## Matched units

| Unit | Instructions | Bytes | Batch |
| --- | ---: | ---: | --- |
| `fn_80160020` | 22/22 | 88 | W3-A |
| `fn_80195f0c` | 26/26 | 104 | W3-A |
| `fn_80196258` | 27/27 | 108 | W3-A |
| `fn_8019635c` | 27/27 | 108 | W3-A |
| `fn_80196458` | 27/27 | 108 | W3-A |
| `fn_801966b8` | 26/26 | 104 | W3-B |
| `fn_801951d8` | 31/31 | 124 | W3-B |
| `fn_8019d450` | 99/99 | 396 | W3-C |
| `fn_801b4944` | 33/33 | 132 | W3-C |
| `actor_health_info` | 20/20 | 80 | W3-E |
| `actor_physics_floating` | 20/20 | 80 | W3-E |
| `actor_associates` | 23/23 | 92 | W3-E |
| `actor_draw_info` | 23/23 | 92 | W3-E |
| `actor_gravity` | 27/27 | 108 | W3-E |

## Source levers

- Store order and float-array indexing:
  `fn_80160020`, `fn_80195f0c`, `fn_80196258`, `fn_8019635c`,
  `fn_80196458`, `fn_801951d8`.
- Struct-by-value argument: `fn_801966b8` passes a `Vec3` by value.
- Loop induction and operand order: `fn_8019d450`.
- `fn_801b4944` required the retail vtable-base register shape.
- `actor_gravity` uses `lbl_80267CC4` for the `1.0f` comparison, a
  `volatile int dummy[2]` frame anchor, and the constructor return value.

## Actor symbol renames

Five retail placeholders were renamed to the compiler spellings:

| Old | New | Address |
| --- | --- | --- |
| `fn_800D6A44` | `AddHealthInfo__6CActor` | `0x800D6A44` |
| `fn_800D6998` | `AddFloatingPhysics__6CActor` | `0x800D6998` |
| `AddAssociates__6CActorFv` | `AddAssociates__6CActor` | `0x800D68E0` |
| `fn_800D69E8` | `AddDrawInfo__6CActor` | `0x800D69E8` |
| `fn_800D6B38` | `SetGravityEffect__6CActorf` | `0x800D6B38` |

Call sites in `fn_80194758.cpp`, `fn_80197548.cpp`, and `fn_801b4090.cpp`
were updated to the new spellings. The linked DOL is unchanged.

## Verification

- `tools/verify_unit.py game/<unit> --all`: `OK` for every function.
- `tools/asmcheck.py`: 0 asm instructions for all fourteen.
- ObjDiff: `100.0%` / `complete: true`.
- `ninja build/GJXP51/main.dol` then
  `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`.

## Blocked

`fn_801ade40`, `fn_8019b7d4`, `fn_801a7d10`, `fn_8019cd28`,
`fn_80195d9c`, `fn_801b49c8`, `fn_8019ec60`, `fn_801ab47c`, and
`fn_801b1c18` remain `NonMatching` on scheduling or allocation ties.
