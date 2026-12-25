# Step 5a: creatures on one shared `CCreature` (2026-12-25)

Result for the 59 files of the list: **37 converted, 37 exact, 419 functions, none lost.** The other 22 have no actor class to convert (list below). No file had to go back to its old form.
The raw offsets into objects in these files (about 240 by a text search) are gone. About 270 functions are methods now.

## New headers

| Header | Content |
|---|---|
| `src/game/creature_class.hpp` | `CGeneralAi` and `CCreature` (1,400 bytes): virtual functions of slots 98 to 211, other functions, all fields. The compiler checks the size and 16 offsets. |
| `src/game/creature_species.hpp` | The enemies: `CSnuffle`, `CKrunk`, `CHulk`, `CHobbleTrod`, `CModdax`, `CFlemblossom1`, `CFlemblossom2`, `CFlopper`, `CGhost`, `CWhisper`, `CSnicker`, `CTikTok`, `CYabuGuard`, `CSimpleCreature`, `CBossCreature`; the small inline functions that they share |
| `src/game/creature_bosses.hpp` | `Bosses::CBaseYabu`, `CBaseNormalYabu`, `CNormalYabu2` with `CYabuBigFireball`, `CMonsterYabu` |
| `src/game/creature_respawner.hpp` | `CCreatureRespawner`, `CGenerator`, the two monitors of the player, `CTracker`, `CPlayerProxy`, `CWindShip`, `CDialogBackground`, `CWings`, `CAttachment` |
| `src/game/minigame_ai_class.hpp` | `CStateMachine`, `CBaseVexxAI`, `MiniGame::CRingsGameAI` and its states |

`CSliph` stands in `enemies_csliph_modes.cpp`: only that file uses it.

## Evidence

- **Virtual functions:** the retail method table lbl_802C2830 with the symbols of the PS2 build. Overrides: the table of each class.
- **Fields:** the constructor (0x801C3840), the destructor and the property tables of `ParseProperty`. "property" in a comment gives the name in the table (`led`, `cipt`, `cnb_kick`). The words for the names are inferred.
- 31 members of `CCreature` have no evidence and are called `unknownN`. Functions with only an address keep it, with the slot or the PS2 name in a comment.
- On the PS2, `CGeneralAi` has the three targets and stands before `CCreature`. On the GameCube they are the last members of `CCreature` (1312, 1340, 1368), so `CGeneralAi` has only functions here.

Classes that were not known before, or had a wrong name:

| Address | Class | Evidence |
|---|---|---|
| table lbl_802CBAB8 ("Blower" in the old sources) | `CSnuffle` | modes Suck and Blow, order and code of the PS2 functions, properties `sb..` |
| table lbl_802C7810 | `CModdax` | overrides the same five functions as on the PS2; strong, not proved |
| table lbl_802C2188 | `CSimpleCreature` | order and code of the PS2 functions |
| table lbl_802C1AE0, constructor 0x801CF80C | `CBossCreature` | `__dt__Q26Bosses9CBaseYabuFv` of the PS2 calls its destructor. The symbol of the constructor says `CCreature` by mistake. |
| tables lbl_802CF898 and lbl_802CFBB0 | not known | the names `CSoundFollower` and `CWavingProjectile` are inferred |

The size check found one error: the "field" at 1404 of `CBaseYabu` is only the alignment of `CBossCreature` (1,408 bytes).

## Source forms that keep the match

For the playbook, which this session was not allowed to change:

- **A load of a constant moves before the stores of fields.** Retail keeps the order when the store goes through a plain reference: `template <class T> inline void Assign(T& field, const T& value) { field = value; }`.
  Used in the constructors of `CDialogBackground` and `CSpawnedSet`, and for a copy of a returned vector in `CPlayerLineMonitor::TurnOn`. The name of the helper is inferred.
- **Retail shares the end of several virtual calls that return an `int`.** `EnterMode` (`int entered = creature->SetMode(mode); if (!entered) return 0; return entered;`) does it. It is the `int` form of the known `ChangeMode`.
  A plain `return SetMode(n)` in each branch gives 160 bytes, retail has 168 (`CYabuGuard::EnterRecoverOrNextBestMode`).
- **`p[i]` against `*(p + i)`:** `vector3* found = m_points + target; point = *found;` keeps the offset of the array in the index (`GetReappearPoint`).
- **A table in a class of its own** (`CHealthTable::At`) gives `lfsx` where a plain array gives an addition.
- **Method tables:** GCC writes the table into the file that defines the first virtual function of a class. Each class here declares its destructor first, and no file defines it, so no table appears in the wrong place.

## What is not converted, and why

- **Constructors, destructors and `Make`** are still plain functions that write the method table with `SetMethodTable`. `pair_methods.py` has no rule for `_vt.<Class>`, and the tables are step 5b. The constructor of `CMonsterYabu` is a real one:
  its two table names were paired before.
- **`fn_801CC970` and `fn_801E6C38`** (slot 1, the type of the class) stay plain functions for the same reason.
- **`CliffCheckSphereCast`** keeps 128 bytes for a `CCollision` of 104, as before the conversion (it was `int words[32]`). With 104 the frame is 24 bytes too short, 68 of 80 instructions. Nine other forms did not give it. The comment in the source says so.
- **`CGenerator::fn_801E461C`** calls `WorldPosition` as a plain function: retail puts two results directly into variables that already exist, which a method call in C++ cannot say.
- **Template names:** the states of the rings game have PS2 names with `<...>`, so their functions stay plain. The table lbl_802D12C0 is `CRingsGameAI` by its constructor; the long name of its destructor is probably wrong.

Files without an actor or creature class (22): `frame_store`, `game_controllers_front`, `mesh_iff_loader`, `motion_blur`, `motion_blur_draw`, `platform_messages`, `prism_blur`, `prism_blur_draw`, `quad_renderer`, `radial_blur`, `radial_blur_draw`,
`render_stage`, `ribbon_batch`, `shimmer_effect`, `shimmer_effect_draw`, `snapshot_effect_base`, `snapshot_filter`, `snapshot_filter_reset`, `static_mesh_resource`, `suck_hole_effect`, `water_resource`, `water_warp`.
They are screen effects, resources and messages. `prism_blur_draw` and `water_warp` read a camera through structures of `minigame_decls.hpp` and `world_effects_front.hpp`; that needs a shared `CCamera` first. `static_mesh_resource` and
`water_resource` have a few raw offsets of their own resources. These files fit a later round for effects and resources.

## Wishes for shared files

- **`actor.hpp`, `CActor`:** `SetAnimationMultiplier` has a second parameter, an `int` (probably after the number, as in `SetAnimationMultiplier__9CGeometryFfi`): three files pass 1 in r4 (`enemies_brute_walk`, `enemies_chulk_modes`, `enemies_cshadowminion`). Add `UseGroundInfo(int)`, `SetHealth(float, int, int)`,
  `TakeLinksFrom(CActor&)`, `GetHotPoint(int, matrix4&) const`, `SetObjectToWorld(const matrix4&)`, and 0x800D6D0C (sets `m_maximumDrawDistance`). `m_motion` can be `CActorMotion*`, `m_startAngles` a `radian3`.
- **`actor.hpp`, `CLevel`:** `Player(int)`, `Camera(int)`, `YAxis()`, `FindClosestBlockingCollisionFromSphere`; the fields gravity at 56, the actors at 172, chasers at 900, targets at 920.
- **`actor_components.hpp`:** `CActorTypeInfo::m_name` at 16. `CGroundInfo` has an `ActorRef` at 52. `ActorRef` needs a test for "empty" (retail reads the third word directly).
- **`CPlayerObject`:** creatures read `m_attackKind` (1980), `m_attackNumber` (1984) and `m_bounceKind` (2220) through `CAttackingPlayer`, and the mini game reads 2124 through `IsIt`. The shared class can replace both.
- **`pair_methods.py`:** a rule for `_vt.<Class>` and one for names of nested classes such as `CGeneralAi::CTarget::operator()`.
- **`names.tsv`:** 0x801CF80C is the constructor of `CBossCreature`, 0x801C3840 the one of `CCreature`. The comments "PS2: X" in the new headers are suggestions for about 40 more functions; they need the usual check.

## Open points

- 0x801C0004-0x801C04DC are modes of `CMonsterYabu` without names.
- The other files of the creatures still use `creature.hpp` and the `enemies_*.hpp` headers. They can move to `creature_class.hpp` in the same way.
