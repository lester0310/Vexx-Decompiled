// Vexx (GJXP51) - C runtime: the functions that run before main and after exit
// Data only: .ctorsdtors 0x80256F40 - 0x80257100
//
// Nobody wrote these lists: the original linker made them from the .ctors and .dtors sections of the files, in link order. Each entry is the static
// initializer or the clean-up function that the compiler made for one source file. The layout (-1, functions, 0) is that of GCC's crtstuff.c.
// Here they are written out, because this linker gives them no section of their own. A port leaves this file out: its own compiler makes the lists.

typedef void (*func_ptr)(void);

#define LIST __attribute__((section(".ctorsdtors"), aligned(32)))

extern void _GLOBAL__I_GC_Engine_cpp(void);
extern void _GLOBAL__I_GC_Font_cpp(void);
extern void _GLOBAL__I_GC_DVD_cpp(void);
extern void _GLOBAL__I_GC_Video_cpp(void);
extern void _GLOBAL__I_GC_Draw_cpp(void);
extern void _GLOBAL__I_snapshot_effect_cpp(void);
extern void _GLOBAL__I_Game_cpp(void);
extern void _GLOBAL__I_GameAllocator_cpp(void);
extern void _GLOBAL__I_scene_level_management_suite_cpp(void);
extern void _GLOBAL__I_LevelFragments_cpp(void);
extern void _GLOBAL__I_Link_cpp(void);
extern void _GLOBAL__I_LinkCause_cpp(void);
extern void _GLOBAL__I_LinkConditional_cpp(void);
extern void _GLOBAL__I_LinkEvent_cpp(void);
extern void _GLOBAL__I_PredefinedLinkEvents_cpp(void);
extern void _GLOBAL__I_NavData_cpp(void);
extern void _GLOBAL__I_PartDef_cpp(void);
extern void _GLOBAL__I_Particle_cpp(void);
extern void _GLOBAL__I_SwooshSystem_cpp(void);
extern void _GLOBAL__I_debug_channels_cpp(void);
extern void _GLOBAL__I_Font_cpp(void);
extern void _GLOBAL__I_Actor_cpp(void);
extern void _GLOBAL__I_ActorTypeList_cpp(void);
extern void _GLOBAL__I_LightningBolt_cpp(void);
extern void _GLOBAL__I_Prop_cpp(void);
extern void _GLOBAL__I_Region_cpp(void);
extern void _GLOBAL__I_Widget_cpp(void);
extern void _GLOBAL__I_ActorSpecialties_cpp(void);
extern void _GLOBAL__I_follow_camera_parameters_cpp(void);
extern void _GLOBAL__I_CollisionOctree_cpp(void);
extern void _GLOBAL__I_DebugEventCounters_cpp(void);
extern void _GLOBAL__I_game_language_settings_cpp(void);
extern void _GLOBAL__I_DebugRenderCounters_cpp(void);
extern void _GLOBAL__I_Performance_cpp(void);
extern void _GLOBAL__I_x_math_cpp(void);
extern void _GLOBAL__I_x_stdio_cpp(void);
extern void _GLOBAL__I_Layer2_cpp(void);
extern void _GLOBAL__I_JinxedGame_cpp(void);
extern void _GLOBAL__I_JinxedLevel_cpp(void);
extern void _GLOBAL__I_MascotSavedGame_cpp(void);
extern void _GLOBAL__I_VexxAllocator_cpp(void);
extern void _GLOBAL__I_GameHUD_cpp(void);
extern void _GLOBAL__I_HealthMeter_cpp(void);
extern void _GLOBAL__I_InventoryCounters_cpp(void);
extern void _GLOBAL__I_LetterBoxBars_cpp(void);
extern void _GLOBAL__I_PowerBar_cpp(void);
extern void _GLOBAL__I_GameCauses_cpp(void);
extern void _GLOBAL__I_GameEvents_cpp(void);
extern void _GLOBAL__I_GameMaterial_cpp(void);
extern void _GLOBAL__I_PlayerAttack_cpp(void);
extern void _GLOBAL__I_PlayerObject_cpp(void);
extern void _GLOBAL__I_PlayerParms_cpp(void);
extern void _GLOBAL__I_PlayerProxy_cpp(void);
extern void _GLOBAL__I_VexxAI_cpp(void);
extern void _GLOBAL__I_FallAwayGameReferee_cpp(void);
extern void _GLOBAL__I_Referee_cpp(void);
extern void _GLOBAL__I_RingsGameReferee_cpp(void);
extern void _GLOBAL__I_JinxedCamera_cpp(void);
extern void _GLOBAL__I_Mummy_cpp(void);
extern void _GLOBAL__I_Sumo_cpp(void);
extern void _GLOBAL__I_Yabu_cpp(void);
extern void _GLOBAL__I_BlastBug_cpp(void);
extern void _GLOBAL__I_Creature_cpp(void);
extern void _GLOBAL__I_Flopper_cpp(void);
extern void _GLOBAL__I_Flymbee_cpp(void);
extern void _GLOBAL__I_HobbleTrod_cpp(void);
extern void _GLOBAL__I_Krunk_cpp(void);
extern void _GLOBAL__I_Podling_cpp(void);
extern void _GLOBAL__I_Rex_cpp(void);
extern void _GLOBAL__I_ShadowCreep_cpp(void);
extern void _GLOBAL__I_Sliph_cpp(void);
extern void _GLOBAL__I_TikTok_cpp(void);
extern void _GLOBAL__I_Whisper_cpp(void);
extern void _GLOBAL__I_YabuGuard_cpp(void);
extern void _GLOBAL__I_PlayerLineMonitor_cpp(void);
extern void _GLOBAL__I_PlayerProximityMonitor_cpp(void);
extern void _GLOBAL__I_WindShip_cpp(void);
extern void _GLOBAL__I_WallClimber_cpp(void);
extern void _GLOBAL__I_ClimberProbe_cpp(void);
extern void _GLOBAL__I_PlayerClimb_cpp(void);
extern void _GLOBAL__I_FallAwayGameAI_cpp(void);
extern void _GLOBAL__I_JinxedMiniGameAI_cpp(void);
extern void _GLOBAL__I_RingsGameAI_cpp(void);
extern void _GLOBAL__I_SimpleAnimations_cpp(void);
extern void _GLOBAL__I_FreeFollowCameraBehavior_cpp(void);
extern void _GLOBAL__D_GC_Engine_cpp(void);
extern void _GLOBAL__D_GC_Font_cpp(void);
extern void _GLOBAL__D_GC_DVD_cpp(void);
extern void _GLOBAL__D_Game_cpp(void);
extern void _GLOBAL__D_PartDef_cpp(void);
extern void _GLOBAL__D_Font_cpp(void);
extern void _GLOBAL__D_LightningBolt_cpp(void);
extern void _GLOBAL__D_follow_camera_parameters_cpp(void);
extern void _GLOBAL__D_CollisionOctree_cpp(void);
extern void _GLOBAL__D_DebugEventCounters_cpp(void);
extern void _GLOBAL__D_x_stdio_cpp(void);
extern void _GLOBAL__D_Layer2_cpp(void);
extern void _GLOBAL__D_JinxedGame_cpp(void);
extern void _GLOBAL__D_PlayerObject_cpp(void);
extern void _GLOBAL__D_JinxedCamera_cpp(void);
extern void _GLOBAL__D_Sumo_cpp(void);
extern void _GLOBAL__D_Yabu_cpp(void);
extern void _GLOBAL__D_FreeFollowCameraBehavior_cpp(void);

// 0x80256F40, __CTOR_LIST__: __do_global_ctors calls these from the last to the first
func_ptr lbl_80256F40[] LIST = {
    (func_ptr)-1,
    _GLOBAL__I_GC_Engine_cpp,
    _GLOBAL__I_GC_Font_cpp,
    _GLOBAL__I_GC_DVD_cpp,
    _GLOBAL__I_GC_Video_cpp,
    _GLOBAL__I_GC_Draw_cpp,
    _GLOBAL__I_snapshot_effect_cpp,
    _GLOBAL__I_Game_cpp,
    _GLOBAL__I_GameAllocator_cpp,
    _GLOBAL__I_scene_level_management_suite_cpp,
    _GLOBAL__I_LevelFragments_cpp,
    _GLOBAL__I_Link_cpp,
    _GLOBAL__I_LinkCause_cpp,
    _GLOBAL__I_LinkConditional_cpp,
    _GLOBAL__I_LinkEvent_cpp,
    _GLOBAL__I_PredefinedLinkEvents_cpp,
    _GLOBAL__I_NavData_cpp,
    _GLOBAL__I_PartDef_cpp,
    _GLOBAL__I_Particle_cpp,
    _GLOBAL__I_SwooshSystem_cpp,
    _GLOBAL__I_debug_channels_cpp,
    _GLOBAL__I_Font_cpp,
    _GLOBAL__I_Actor_cpp,
    _GLOBAL__I_ActorTypeList_cpp,
    _GLOBAL__I_LightningBolt_cpp,
    _GLOBAL__I_Prop_cpp,
    _GLOBAL__I_Region_cpp,
    _GLOBAL__I_Widget_cpp,
    _GLOBAL__I_ActorSpecialties_cpp,
    _GLOBAL__I_follow_camera_parameters_cpp,
    _GLOBAL__I_CollisionOctree_cpp,
    _GLOBAL__I_DebugEventCounters_cpp,
    _GLOBAL__I_game_language_settings_cpp,
    _GLOBAL__I_DebugRenderCounters_cpp,
    _GLOBAL__I_Performance_cpp,
    _GLOBAL__I_x_math_cpp,
    _GLOBAL__I_x_stdio_cpp,
    _GLOBAL__I_Layer2_cpp,
    _GLOBAL__I_JinxedGame_cpp,
    _GLOBAL__I_JinxedLevel_cpp,
    _GLOBAL__I_MascotSavedGame_cpp,
    _GLOBAL__I_VexxAllocator_cpp,
    _GLOBAL__I_GameHUD_cpp,
    _GLOBAL__I_HealthMeter_cpp,
    _GLOBAL__I_InventoryCounters_cpp,
    _GLOBAL__I_LetterBoxBars_cpp,
    _GLOBAL__I_PowerBar_cpp,
    _GLOBAL__I_GameCauses_cpp,
    _GLOBAL__I_GameEvents_cpp,
    _GLOBAL__I_GameMaterial_cpp,
    _GLOBAL__I_PlayerAttack_cpp,
    _GLOBAL__I_PlayerObject_cpp,
    _GLOBAL__I_PlayerParms_cpp,
    _GLOBAL__I_PlayerProxy_cpp,
    _GLOBAL__I_VexxAI_cpp,
    _GLOBAL__I_FallAwayGameReferee_cpp,
    _GLOBAL__I_Referee_cpp,
    _GLOBAL__I_RingsGameReferee_cpp,
    _GLOBAL__I_JinxedCamera_cpp,
    _GLOBAL__I_Mummy_cpp,
    _GLOBAL__I_Sumo_cpp,
    _GLOBAL__I_Yabu_cpp,
    _GLOBAL__I_BlastBug_cpp,
    _GLOBAL__I_Creature_cpp,
    _GLOBAL__I_Flopper_cpp,
    _GLOBAL__I_Flymbee_cpp,
    _GLOBAL__I_HobbleTrod_cpp,
    _GLOBAL__I_Krunk_cpp,
    _GLOBAL__I_Podling_cpp,
    _GLOBAL__I_Rex_cpp,
    _GLOBAL__I_ShadowCreep_cpp,
    _GLOBAL__I_Sliph_cpp,
    _GLOBAL__I_TikTok_cpp,
    _GLOBAL__I_Whisper_cpp,
    _GLOBAL__I_YabuGuard_cpp,
    _GLOBAL__I_PlayerLineMonitor_cpp,
    _GLOBAL__I_PlayerProximityMonitor_cpp,
    _GLOBAL__I_WindShip_cpp,
    _GLOBAL__I_WallClimber_cpp,
    _GLOBAL__I_ClimberProbe_cpp,
    _GLOBAL__I_PlayerClimb_cpp,
    _GLOBAL__I_FallAwayGameAI_cpp,
    _GLOBAL__I_JinxedMiniGameAI_cpp,
    _GLOBAL__I_RingsGameAI_cpp,
    _GLOBAL__I_SimpleAnimations_cpp,
    _GLOBAL__I_FreeFollowCameraBehavior_cpp,
    0,
};

// 0x802570A0, __DTOR_LIST__: crt_destructor_list.c has the address of the first function
func_ptr lbl_802570A0[] LIST = {
    (func_ptr)-1,
    _GLOBAL__D_GC_Engine_cpp,
    _GLOBAL__D_GC_Font_cpp,
    _GLOBAL__D_GC_DVD_cpp,
    _GLOBAL__D_Game_cpp,
    _GLOBAL__D_PartDef_cpp,
    _GLOBAL__D_Font_cpp,
    _GLOBAL__D_LightningBolt_cpp,
    _GLOBAL__D_follow_camera_parameters_cpp,
    _GLOBAL__D_CollisionOctree_cpp,
    _GLOBAL__D_DebugEventCounters_cpp,
    _GLOBAL__D_x_stdio_cpp,
    _GLOBAL__D_Layer2_cpp,
    _GLOBAL__D_JinxedGame_cpp,
    _GLOBAL__D_PlayerObject_cpp,
    _GLOBAL__D_JinxedCamera_cpp,
    _GLOBAL__D_Sumo_cpp,
    _GLOBAL__D_Yabu_cpp,
    _GLOBAL__D_FreeFollowCameraBehavior_cpp,
    0,
};
