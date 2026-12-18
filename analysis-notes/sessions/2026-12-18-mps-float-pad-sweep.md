# 2026-12-18 — `-mps-float` replaces `volatile` frame pads (sweep)

## Summary

Follow-up to the lever found on `fn_80166250` (commit cdef3ec): when retail built
a function with paired singles, `-mps-float` reserves 8 extra bytes per
callee-saved FPR (plus 8-byte alignment). Many units had a never-accessed
`volatile` pad local to fake that space. This sweep removed the pad and added
`extra_cflags=["-mps-float"]` to the unit's `Object(...)` in `configure.py`,
keeping the change only when `verify_unit.py --all` stayed the same or improved.

- Candidates: 163 units with a `volatile` pad-style local (`pad*`, `dummy*`,
  `stack_pad`, `qp`, `reserve*`, `reservation`) in `src/game/*.cpp`.
- **Converted: 155 units** (148 `Matching`, 7 `NonMatching`).
- Kept their pad: 8 units (below).
- Gates after the sweep: every converted `Matching` unit `OK N/N` (same output as
  before), `ninja build/GJXP51/main.dol && shasum -a 1 -c config/GJXP51/build.sha1`
  OK, `asmcheck.py` 0 asm on all converted units, report and dashboard regenerated.

Method: trial-convert all candidates at once, rebuild those objects, then diff the full
`verify_unit.py --all` output for each unit against a baseline captured before the change.
149 of the first 156 were byte-identical; the extra 5 found by a wider
search (`fn_8017a918`, `fn_801a02d0`, `fn_80196d60`, `fn_80198f9c`,
`player_water_current`) all stayed OK.

## Kept the pad (reverted) and why

| Unit | Status | Result with pad removed + `-mps-float` |
|---|---|---|
| `collision_octree_query` | Matching | `SignedDistanceToBoundary` (which has no pad) drops 276→264/276: the flag is per TU, so its frame changes too. Not splittable without moving functions. |
| `scene_effects_swoosh_runtime_suite` | NonMatching | `fn_800A981C` 23/25 → 15/25 (TU-wide flag hurts other functions). |
| `fn_8016f340` | Matching | 175/175 → size 696/700: the 48-byte pad (`int[12]`) is more than the paired-single space. |
| `fn_801746a0` | NonMatching | size 588 → 584/640 (further from retail). |
| `fn_8018988c` | NonMatching | size 796 → 788/856 (further from retail). |
| `fn_8017416c` | NonMatching | size 768 → 772/864. Closer, but the score can't be compared across a size change, so it was kept as is to be safe. Worth a retry when the unit is next worked on. |
| `fn_80165618` | NonMatching | Not a pure pad: the code stores `-1` into the `volatile char pad[4]`. |
| `fn_801607fc` | Matching | Not a pure pad: `volatile char range[4]` is read through `rp`. |

Not candidates: `collision_octree_load_faces` (`volatile int a` member of an init
struct) and `fullscreen_effects` (`volatile float f32` value temporary).

## NonMatching units converted

`fn_8015ddf8` went from 65/119 to 66/119. The other six (`fn_8017124c`, `fn_80199978`,
`fn_8019c594`, `fn_8019ef88`, `fn_8019f818`,
`wallinfrontofplayer_13cplayerobjectcfrc10ccollision`) give byte-identical
verify output with no pad.

## Converted units

- `actor_gravity`
- `collision_octree`
- `collision_octree_leaf`
- `cvexxcountdownlinkevent_starttimer`
- `cvexxtextmessage_assignandformattext`
- `fn_8015a830`
- `fn_8015c6a8`
- `fn_8015d264`
- `fn_8015ddf8` (NonMatching)
- `fn_8015f0bc`
- `fn_80161d70`
- `fn_801667e0`
- `fn_8016b604`
- `fn_8016bc9c`
- `fn_8016be28`
- `fn_8016bfb4`
- `fn_8016c218`
- `fn_8016c64c`
- `fn_8016c970`
- `fn_8016cabc`
- `fn_8016cd20`
- `fn_8016d41c`
- `fn_8016d960`
- `fn_8016dd68`
- `fn_8016e194`
- `fn_8016e51c`
- `fn_8016e6b8`
- `fn_8016e808`
- `fn_8016ec40`
- `fn_8016ef28`
- `fn_8016f20c`
- `fn_8016f5fc`
- `fn_80170358`
- `fn_801710f0`
- `fn_8017124c` (NonMatching)
- `fn_801716a4`
- `fn_80171858`
- `fn_801719e0`
- `fn_80172190`
- `fn_80172944`
- `fn_80173618`
- `fn_80173f94`
- `fn_801752f4`
- `fn_80175a7c`
- `fn_80179684`
- `fn_80179a58`
- `fn_8017a108`
- `fn_8017a918`
- `fn_8017ad40`
- `fn_8017c5cc`
- `fn_8017c76c`
- `fn_8017f8d8`
- `fn_8017fe1c`
- `fn_80189048`
- `fn_8018a288`
- `fn_8018eea0`
- `fn_8018f14c`
- `fn_801934fc`
- `fn_80193ad4`
- `fn_80194424`
- `fn_80194884`
- `fn_80196d60`
- `fn_801970a8`
- `fn_8019854c`
- `fn_801986f0`
- `fn_80198f9c`
- `fn_80199978` (NonMatching)
- `fn_8019a564`
- `fn_8019aa64`
- `fn_8019ad44`
- `fn_8019b6e4`
- `fn_8019c594` (NonMatching)
- `fn_8019ef88` (NonMatching)
- `fn_8019f818` (NonMatching)
- `fn_8019fa60`
- `fn_8019fe00`
- `fn_801a02d0`
- `fn_801a330c`
- `fn_801a33e8`
- `fn_801a3674`
- `fn_801a530c`
- `fn_801a76c8`
- `fn_801a7e98`
- `fn_801a8f48`
- `fn_801a91d0`
- `fn_801a9250`
- `fn_801a92c8`
- `fn_801a9328`
- `fn_801a9510`
- `fn_801a9588`
- `fn_801a95f4`
- `fn_801a96e8`
- `fn_801a9bfc`
- `fn_801aa2d8`
- `fn_801aa780`
- `fn_801aaf68`
- `fn_801ab75c`
- `fn_801ac6d0`
- `fn_801ac764`
- `fn_801ac7c4`
- `fn_801ac824`
- `fn_801acc84`
- `fn_801ad570`
- `fn_801ad754`
- `fn_801adac0`
- `fn_801adc5c`
- `fn_801ae2c0`
- `fn_801ae710`
- `fn_801aea88`
- `fn_801af5fc`
- `fn_801af708`
- `fn_801afd88`
- `fn_801b0edc`
- `fn_801b1644`
- `fn_801b1a48`
- `fn_801b2e5c`
- `fn_801b2fcc`
- `fn_801b3dd4`
- `fn_801b3f04`
- `fn_801b5050`
- `fn_801b59ac`
- `fn_801b5ae4`
- `fn_801b5b40`
- `fn_801b630c`
- `fn_801b67fc`
- `fn_801b6f00`
- `fn_801b8bb4`
- `fn_801b99a4`
- `fn_801b9e0c`
- `fn_801ba418`
- `fn_801ba9f4`
- `fn_801bb820`
- `handlehey_q26bosses12cnormalyabu2fr6cactorp6cactorpccf`
- `handlehey_q26bosses15cbasenormalyabufr6cactorp6cactorpccf`
- `player_angle_smoothing`
- `player_carry_weight`
- `player_cliff_reach`
- `player_cliff_recovery`
- `player_cliff_swing`
- `player_death_sequence`
- `player_glide_movement`
- `player_glide_turning`
- `player_health_heal`
- `player_heart_absorb`
- `player_jump_transitions`
- `player_ledge_hop`
- `player_portal_enter`
- `player_spin_cutoff`
- `player_suit_revert`
- `player_swim_boost`
- `player_swim_drift`
- `player_swim_idle`
- `player_swim_input`
- `player_water_current`
- `wallinfrontofplayer_13cplayerobjectcfrc10ccollision` (NonMatching)
