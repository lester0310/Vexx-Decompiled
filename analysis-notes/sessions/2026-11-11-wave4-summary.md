# Matching Wave 4 summary — 2026-11-11

Five token-limited agents worked 30 units in isolated worktrees. Base commit
`e2cca04`; final integration `5f67cab` plus W4-A.

## Result

| Metric | Wave 4 start | Wave 4 end |
| --- | ---: | ---: |
| Complete units | 1,138 | **1,148** |
| Matched functions | 1,704 | **1,715** |
| Matched code bytes | 136,152 | **137,804** |
| Matched code | 5.58% | **5.65%** |
| Byte-complete code | 100,600 | **102,252** |

Ten units and eleven functions were recovered. The retail DOL SHA-1 verifies.

| Batch | Matched | Units |
| --- | ---: | --- |
| W4-A | 1 | `fn_80193cc4` |
| W4-B | 1 | `fn_80193f28` |
| W4-C | 3 | `player_camera_check`, `player_cliff_turn`, `player_water_exit` |
| W4-D | 1 | `player_swim_force` (2 functions) |
| W4-E | 4 | `actor_specialties`, `cgameconditional_createlinkconditional`, `minigame_ring_pickup`, `cjinxedcamera_addfollowadditionalmovement` |

## Symbol work

- `CPlayerObject::SwimForceScale` → `fn_80196C08`
- `AddSpecialties__6CActorFv` → `AddSpecialties__6CActor`
- `CGameConditional::CreateLinkConditional` →
  `CreateLinkConditional__16CGameConditionalPCc`
- `MiniGame::CSubtractRingPickup::HandleCollisionToActor` → compiler spelling
- `CJinxedCamera::AddFollowAdditionalMovement` → `AddFollowAdditionalMovement`

Actor call sites in `actor_tracking.cpp` and `actor_physics_tumbling.cpp` were
updated; the linked DOL is unchanged.

## Blocked

- Frame size / stack-array rematerialization: `fn_801a7a48`, `fn_80196f8c`,
  `fn_80196c74`, `player_angle_smoothing`.
- Register allocation or scheduler ties: `fn_80193624`, `fn_80196814`,
  `fn_801a3bbc`, `fn_8019bb04`, `fn_80189190`, `player_glide_roll`,
  `player_glide_landing`, `player_vtable_dispatch`.
- Bool materialization / block placement: `fn_8019ba54`,
  `player_attack_end`, `player_jump_transitions`, `fn_801b2c84`.
- Codegen/byte-order shape: `fn_801609dc`.

## Wave 5 recommendation

1. Continue the remaining leaf queue, but avoid the frame-size/register-matrix
   classes unless a new lever is identified.
2. Prioritize units with symbol-only or `.rodata`-split differences; those
   convert quickly.
3. Keep the redundant-`mr` class excluded.
4. The token-limited setup is stable: shared brief, preconfigured worktrees,
   checked-in verifier, two experiments per unit, terse reports.
