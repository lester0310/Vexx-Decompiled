# 2026-12-23: back range 0x8007A734-0x80080610 (materials_effects)

Stopped early at about 02:56 CST on the coordinator's request (usage limit). Nothing is split or promoted; the suite source is unchanged.
No `verify_unit.py --all`, `asmcheck.py` or DOL gate was run on these files, only the range check below.

| Source | Range | State |
|---|---|---|
| `basic_physics.cpp` | 0x8007A734-0x8007B214 | see output |
| `motion_blur_fullscreen_effect.cpp` | 0x8007B214-0x8007B340 | see output |
| `post_effects.cpp` | 0x8007B340-0x8007B84C | see output |
| `post_processing.cpp` | 0x8007B84C-0x8007C52C | see output |
| not written | 0x8007C52C-0x80080610 | prism and radial blur, suck hole, water warp, sound info, sound manager, sounds |

## Measured output (all built with `-mps-float`)

`CONST` = equal except that constants use this object's own `.rodata`; the constant values were compared with the retail image.

```
basic_physics.cpp
FAIL  fn_8007A734 size 256/248
CONST fn_8007A82C 182/192
CONST fn_8007AB2C 328/344
FAIL  __ct__13CBasicPhysicsFv 6/26
CONST SetMass__13CBasicPhysicsFf 16/24
EXACT fn_8007B154 14/14
EXACT CorrectSpeed__13CBasicPhysicsFv 34/34
TOTAL EXACT=2 CONST=3 FAIL=2

motion_blur_fullscreen_effect.cpp
CONST fn_8007B214 21/23
EXACT fn_8007B270 12/12
EXACT fn_8007B2A0 20/20
EXACT fn_8007B2F0 8/8
EXACT fn_8007B310 10/10
EXACT fn_8007B338 1/1
EXACT fn_8007B33C 1/1
TOTAL EXACT=6 CONST=1 FAIL=0

post_effects.cpp
EXACT fn_8007B340 71/71
EXACT fn_8007B45C 13/13
EXACT fn_8007B490 19/19
EXACT CPostEffects::DeleteAllEffects 35/35
EXACT fn_8007B568 48/48
EXACT fn_8007B628 21/21
EXACT fn_8007B67C 26/26
EXACT fn_8007B6E4 42/42
EXACT fn_8007B78C 24/24
EXACT fn_8007B7EC 24/24
TOTAL EXACT=10 CONST=0 FAIL=0

post_processing.cpp
FAIL  fn_8007B84C size 252/256
EXACT fn_8007B94C 70/70
FAIL  fn_8007BA64 size 304/308
EXACT fn_8007BB98 2/2
FAIL  __ct__Q215CPostProcessing7CEffectFPCc size 136/140
EXACT fn_8007BC2C 30/30
EXACT fn_8007BCA4 1/1
EXACT fn_8007BCA8 1/1
EXACT fn_8007BCAC 1/1
EXACT fn_8007BCB0 13/13
EXACT fn_8007BCE4 51/51
EXACT fn_8007BDB0 1/1
EXACT fn_8007BDB4 1/1
EXACT fn_8007BDB8 1/1
EXACT fn_8007BDBC 17/17
EXACT CPostProcessing::Remove 17/17
EXACT fn_8007BE44 56/56
EXACT CPostProcessing::AddFullscreenEffect 13/13
EXACT fn_8007BF58 35/35
EXACT AddEffect__15CPostProcessingFPQ215CPostProcessing7CEffect 13/13
EXACT fn_8007C018 38/38
EXACT fn_8007C0B0 43/43
EXACT fn_8007C15C 43/43
EXACT fn_8007C208 26/26
EXACT fn_8007C270 26/26
EXACT fn_8007C2D8 26/26
FAIL  fn_8007C340 56/60
FAIL  fn_8007C430 58/62
EXACT CGame::RemoveThreading 1/1
TOTAL EXACT=24 CONST=0 FAIL=5

```

The shared `rangecheck.py` never reports `CONST`: it looks up relocations at the instruction, but ADDR16 relocations sit at +2.
The output above comes from a corrected copy (`scratchpad/me/rangecheck2.py`, not in the repository).

## Open

- `fn_8007A734`: 256/248 bytes. For mass 0 retail loads 1e30 first and shares both stores with the `>= 1e30` branch. The PS2 build calls
  `SetMass` three times (1e30, 0, mass). Hand-written stores and inline `SetMass(1e30f)` both gave 256.
- `__ct__13CBasicPhysicsFv`: 6/26. The store order is close; retail loads 0.0 first and the other two constants later. Tried: `Set(0,0,0)`
  (2/26), direct chains (92 bytes instead of 104), inline `SetMass(1e30f)` (1/26), a real constructor and a wrapper (both 6/26).
- `post_processing.cpp`: any `FAIL` in the output has had no matching attempt beyond the first draft.

## Next step

Look at the `FAIL` lines of `post_processing.cpp`, then write the two blur effects (0x8007CA94-0x8007D2EC: small, nearly identical pairs),
then `CSoundInfo` and `CSoundManager` (0x8007E83C-0x8007F0F4, small wrappers). `Volume` and `Pan` (0x80080388, 0x800804CC) have the
structure of `fn_80080610` in `sounds_tail.cpp`. The virtual table layout is in `materials_effects_types.hpp`.

## New levers

- An out-of-line copy written as a wrapper around the inline member schedules differently from a direct body: `SetMass` 14/24 as a
  wrapper, equal except for constants with the body written out.
- 8 extra frame bytes per saved FPR prove `-mps-float` here: `CorrectSpeed` 26/34 without, 34/34 with.
- Index a member vector through its owner each time (`game->levels[i]`), not through a local reference: this gives the extra copy of the
  vector address (`fn_8007B340`: 276 of 284 bytes before, exact after).
- `int hasMass() const { return mass > 0.0f; }` gives the `mfcr`/`rlwinm` test at the start of `fn_8007AB2C`.
