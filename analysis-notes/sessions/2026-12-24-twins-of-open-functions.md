# Open functions with a matched twin

`python3 tools/search/find_twins.py` lists open functions with the same instructions as a matched one (unit, function, number of instructions, twin).
The body of the twin usually fits with other types. List of 2026-12-24, after `engine_audio_render_context_suite`:

```
bosses_yabu_final_encounter CSnicker::EnterSwoopAttack 16 <- bosses_csumo_801b5720 BouncePlayer__Q26Bosses5CSumo
bosses_yabu_final_encounter fn_801BD7A8 37 <- enemies_rex_hidden fn_801DBD0C
bosses_yabu_final_encounter fn_801BE1F0 37 <- enemies_rex_hidden fn_801DBD0C
bosses_yabu_final_encounter fn_801BF5B8 37 <- enemies_rex_hidden fn_801DBD0C
bosses_yabu_final_encounter fn_801BD884 12 <- enemies_predator_path_choice fn_801DA200
bosses_yabu_final_encounter fn_801BE118 20 <- fn_801bcdcc fn_801BCDCC
bosses_yabu_final_encounter fn_801BE3AC 12 <- camera_behavior fn_801169CC
bosses_yabu_final_encounter fn_801BE73C 48 <- enemies_cshark fn_801C09F0
enemies_world_combat_tail fn_801F5874 28 <- prism_blur fn_801F24E0
engine_audio_render_context_suite fn_80249264 52 <- engine_quaternion_spline_trees PushPoint__7CSwooshFRQ25x_std46list<8CPosType,Q25x_std20allocator<8CPosType>>R8CPosType
engine_audio_render_context_suite fn_8024EAC8 79 <- engine_audio_render_context_suite fn_80248F2C
engine_camera_mesh_transform_suite fn_802407BC 79 <- engine_audio_render_context_suite fn_80248F2C
engine_audio_render_context_suite fn_8024F250 13 <- container_vector_copies CCreature::GetLeashAndPatrolPropertiesFrom
engine_camera_mesh_transform_suite Reduce__52CActorInfoList<6CActor,Q27CPortal16CNearbyActorInfo>Fv 54 <- engine_bucket_allocator_bridge fn_8024FD70
engine_camera_mesh_transform_suite erase__Q25x_std156list<Q25x_std54pair<17safe_ptr<6CActor>,Q27CPortal16CNearbyActorInfo>,Q25x_std75allocator<Q25x_std54pair<17safe_ptr<6CActor>,Q27CPortal16CNearbyActorInfo>>>FQ35x_std156list<Q25x_std54pair<17safe_ptr<6CActor>,Q27CPortal16CNearbyActorInfo>,Q25x_std75allocator<Q25x_std54pair<17safe_ptr<6CActor>,Q27CPortal16CNearbyActorInfo>>>8iterator 43 <- actor_list_erase erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator
engine_camera_mesh_transform_suite fn_802421E0 39 <- engine_bucket_allocator_bridge fn_8024FA30
engine_camera_mesh_transform_suite fn_8024335C 48 <- fn_80227A94 fn_80227ECC
engine_camera_mesh_transform_suite fn_80243C80 59 <- engine_level_runtime_tail fn_8025442C
engine_camera_mesh_transform_suite fn_80243FC8 75 <- engine_audio_render_context_suite fn_8024C310
engine_camera_mesh_transform_suite fn_80245D54 65 <- lightning_navlink_quaternion fn_8022DD98
engine_camera_mesh_transform_suite fn_80245EBC 65 <- lightning_navlink_quaternion fn_8022DD98
engine_camera_mesh_transform_suite fn_80245FC0 65 <- lightning_navlink_quaternion fn_8022DD98
engine_level_runtime_tail fn_80253ECC 143 <- input_event_bindings fn_80251110
scene_level_management_suite __ct__12CHistoryItemFv 7 <- text_group fn_80082E20
scene_particles_link_events_suite fn_800575F4 29 <- nav_data_traversal fn_8022B08C
scene_paths_physics_suite fn_80079BA0 4 <- nav_node fn_80076F7C
```
