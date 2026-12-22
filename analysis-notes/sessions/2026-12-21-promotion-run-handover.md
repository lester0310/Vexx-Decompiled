# Promotion run: handover (2026-12-21)

Eight units (212 functions) were promoted in this batch, on top of the 13 units landed just before it. All pass
`verify_unit --all`, the `main.dol` SHA-1, `asmcheck` and `lint_fakes`.

| Original unit | Matching now | Still open |
|---|---|---|
| `engine_bucket_allocator_bridge` | `engine_bucket_allocator_bridge` 35, `input_event_bindings` 24 (`-mps-float`) | `fn_80250488` |
| `stl_containers_debug_tail` | same name 9, `container_name_members` 24, `container_vector_members` 36, `container_actor_members` 43 | `fn_802213BC` (hand assembly), `fn_80222684`, `fn_802232CC` |
| `resource_pak_manager` | same name 28, `resource_handle_members` 13 | `fn_80227A94`, `resource_pak_release` |

The units were cut only after the listed source forms were tried; each open unit's `index.md` has what was ruled out.
New levers are in the playbook section "Container and resource code".

## Near matches to pick up next

- `enemies_ccreature_core`: `CCreature::HandleFailedStep` 17/23; `fn_801CF280` 23/27, which needs `-mps-float`. The
  unit owns `.rodata` from 0x802842FC to about 0x802843A8 (end not confirmed).
- `x_strings`: `fn_80016A8C` 100/152.
- `collision_cylinder_damage_bridge`: `fn_801231F8` 62/71, f9/f10 swapped.
- `collision_subspace`: `fn_80122884` 73/86. `fn_8019c594` 101/120. `fn_8019fbc0` 114/144.
- `sdk_os_audio`: `fn_8003153C` 440/444. `sdk_os_alarm`: 5/9 functions.
- `fn_8022b8e0`: byte exact, but owning its constants at 0x8025C6A8 makes the link order circular.

## Not started

- `engine_quaternion_spline_trees` (298 functions): same container family, the best next target for the shared headers
  `x_vector.hpp`, `x_list.hpp`, `resource_table.hpp` and `stl_containers.hpp`.
- `post_processing_effects`: `fn_8021922C` is CodeWarrior code, `fn_8021929C` and `fn_802192F0` are paired-single
  assembly. Write 0x80218608-0x8021922C first; the tail needs a cut.
- `platform_dolphin_sdk_suite` (0x800317D0-0x8003A638, 38/165) holds many original SDK files. Files that look free of
  assembly: OSLink 0x80033280, OSError 0x800325F4, OSFont 0x800329BC, OSResetSW 0x8003395C, OSRtc 0x80033D08,
  OSThread 0x80034710, Pad 0x800356E0, SI 0x80037494, SISamplingRate 0x80038B74, vi 0x80038C7C.
  OSCache, OSContext, OSInterrupt, OSMemory, OSReset, OSSync and OSTime contain assembly and stay open.
