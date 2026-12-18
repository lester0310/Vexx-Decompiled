# Step one: grounded address map — 2026-10-30

Scope: ten largest remaining automatic text spans. Evidence is static disassembly and the existing symbol map; mapped names are inherited labels, not independently recovered source identities. No runtime or new Ghidra analysis was performed.

## Verified boundaries and coverage

| Start | End (exclusive) | Code bytes | Assembly function labels | Named labels |
| --- | --- | ---: | ---: | ---: |
| 0x80159BB4 | 0x80207978 | 712132 | 3486 | 156 |
| 0x80044584 | 0x800ABACC | 423240 | 1662 | 284 |
| 0x800B9FA0 | 0x800FDF70 | 278480 | 944 | 234 |
| 0x80015C30 | 0x8004448C | 190556 | 881 | 72 |
| 0x800FE04C | 0x80123678 | 153132 | 447 | 75 |
| 0x8020860C | 0x802257A8 | 119196 | 379 | 41 |
| 0x8022617C | 0x8023EA30 | 100532 | 578 | 116 |
| 0x8014358C | 0x80159658 | 90316 | 361 | 93 |
| 0x801236B8 | 0x8013890C | 86612 | 350 | 92 |
| 0x800035AC | 0x8000D37C | 39856 | 233 | 38 |

## 0x80159BB4

Source: `build/GJXP51/asm/auto_01_80159BB4_text.s`. Representative mapped functions (exact addresses):

- `0x80159F24`: `CAstaniTranslatingText::Make` (line 266).
- `0x80159F5C`: `CAstaniTranslatingText::__ct` (line 284).
- `0x8015A520`: `CGameHUD::__dt` (line 712).
- `0x8015A5D0`: `CGameHUD::Initialize` (line 763).
- `0x8015A5D4`: `CGameHUD::Update` (line 768).
- `0x8015A704`: `CGameHUD::HideLetterBoxBars` (line 858).
- `0x8015D0D4`: `CHeartCounter::ValueToShow` (line 3864).
- `0x8015F358`: `CGameCause::CreateCause` (line 6325).
- `0x8015F6E4`: `ConditionIsTrue__19CHitByCreatureCauseCFPC6CActorPC6CActorPCv` (line 6586).
- `0x8015FCBC`: `CGameConditional::CreateLinkConditional` (line 7051).
- `0x801600E0`: `CGameEvent::CreateLinkEvent` (line 7368).
- `0x80160900`: `Apply__30CLinkEventToDisplayJinxMessageCFP6CActorP6CActorP6CActor` (line 7952).

Direct call sites counted within this span (not runtime invocation counts):

- `Player__6CLevelCFi`: 333 sites; example `0x8015A63C` in `CGameHUD::Update` (line 798).
- `UpdateEffectiveTime__9CParticleFv`: 249 sites; example `0x801A3348` in `fn_801A330C` (line 84161).
- `AddPhysics__6CActorFv`: 181 sites; example `0x80165A88` in `fn_80165884` (line 13961).
- `x_1oversqrt__Ff`: 170 sites; example `0x8015F138` in `fn_8015F0BC` (line 6166).
- `BuildAngles__15CSchizoRotationFRC10quaternion`: 162 sites; example `0x80162874` in `fn_801624F8` (line 10250).
- `x_sqrt__Ff`: 155 sites; example `0x80168F20` in `fn_80168E9C` (line 17665).
- `__nw__FUi`: 146 sites; example `0x80159F3C` in `CAstaniTranslatingText::Make` (line 273).
- `x_ModAngle__Ff`: 136 sites; example `0x8017A0B0` in `fn_80179CA8` (line 37062).

## 0x80044584

Source: `build/GJXP51/asm/auto_01_80044584_text.s`. Representative mapped functions (exact addresses):

- `0x800448BC`: `CGameControllers::EnableAllRumbles` (line 288).
- `0x800448C8`: `CGameControllers::DisableAllRumbles` (line 295).
- `0x80044C28`: `CHostInfo::FileNameForInitialGameLoad` (line 569).
- `0x80044D24`: `CTreeFileManager::__ct` (line 655).
- `0x800450D8`: `UnmountTree__16CTreeFileManagerFPCc` (line 911).
- `0x8004551C`: `CTreeFileManager::Read` (line 1220).
- `0x800459DC`: `SetFileExistsBehavior__16CTreeFileManagerFb` (line 1552).
- `0x80045AB0`: `CTreeFileManager::Close` (line 1619).
- `0x80045C34`: `CTreeFileManager::Flush` (line 1730).
- `0x80045DD0`: `CleanFileName__16CTreeFileManagerFPCcPc` (line 1871).
- `0x80045E80`: `CLookAheadBuffer::CopyImpression` (line 1926).
- `0x80046980`: `__ct__12CHistoryItemFv` (line 2723).

Direct call sites counted within this span (not runtime invocation counts):

- `LogWarning__5CGameFPCce`: 231 sites; example `0x80045FF0` in `fn_80045EFC` (line 2028).
- `Delete__Q25x_std6stringFv`: 190 sites; example `0x80044C00` in `fn_80044BD0` (line 554).
- `x_strcmp__FPCcT0`: 166 sites; example `0x80045114` in `UnmountTree__16CTreeFileManagerFPCc` (line 928).
- `__nw__19CGameClassAllocatorUi`: 146 sites; example `0x80050694` in `fn_80050654` (line 14002).
- `NarrateLink__5CGameFP6CActorPCce`: 138 sites; example `0x8005A3F0` in `fn_8005A3BC` (line 25786).
- `GetProperty__15CTextFileParserFPvPC9CProperty`: 125 sites; example `0x80051E34` in `fn_80051E0C` (line 15868).
- `x_sincos__FfRfRf`: 104 sites; example `0x80064CE4` in `fn_80064AF4` (line 38444).
- `fn_800B13D0`: 100 sites; example `0x8008E8A4` in `fn_8008E3C4` (line 87283).

## 0x800B9FA0

Source: `build/GJXP51/asm/auto_01_800B9FA0_text.s`. Representative mapped functions (exact addresses):

- `0x800B9FA0`: `CCompiledTextFileParser::GetNext` (line 9).
- `0x800B9FE4`: `CCompiledTextFileParser::RestorePosition` (line 42).
- `0x800BA1C4`: `__ct__6CActorFv_800BA1C4` (line 182).
- `0x800BA2D4`: `__ct__6CActorFPCcPCcPCc_800BA2D4` (line 256).
- `0x800BA420`: `Initialize__6CActorFv` (line 345).
- `0x800BA68C`: `__dt__6CActorFv` (line 505).
- `0x800BBB64`: `WorldPosition__6CActorCFRC7vector3` (line 1930).
- `0x800BBCE8`: `UnscaledWorldPosition__6CActorCFRC7vector3` (line 2037).
- `0x800BBEE4`: `UnscaledWorldDirection__6CActorCFRC7vector3` (line 2174).
- `0x800BC098`: `GetWorldPosition__6CActorCFR7vector3` (line 2293).
- `0x800BC1D4`: `WorldDirection__6CActorCFRC7vector3` (line 2382).
- `0x800BC300`: `LocalPosition__6CActorCFRC7vector3` (line 2467).

Direct call sites counted within this span (not runtime invocation counts):

- `x_sqrt__Ff`: 60 sites; example `0x800BA050` in `fn_800BA00C` (line 74).
- `x_sincos__FfRfRf`: 57 sites; example `0x800BAFD8` in `fn_800BACE8` (line 1160).
- `"max<f>__5x_stdFRCfRCf"`: 49 sites; example `0x800BD0B8` in `Setup__6CActorFv` (line 3448).
- `__opP6CActor__Ct8safe_ptr1Z6CActor`: 47 sites; example `0x800BA768` in `__dt__6CActorFv` (line 564).
- `__nw__19CGameClassAllocatorUi`: 46 sites; example `0x800BAB60` in `fn_800BAA78` (line 856).
- `__nw__FUi`: 46 sites; example `0x800D05A0` in `fn_800D0570` (line 25311).
- `SetCollides__6CActorFi`: 40 sites; example `0x800BE340` in `Update__6CActorFf` (line 4779).
- `Delete__Q25x_std6stringFv`: 39 sites; example `0x800BA924` in `__dt__6CActorFv` (line 690).

## 0x80015C30

Source: `build/GJXP51/asm/auto_01_80015C30_text.s`. Representative mapped functions (exact addresses):

- `0x80015C30`: `Delete__Q25x_std6stringFv` (line 10).
- `0x80015CA4`: `__ct__Q25x_std6stringFRCQ25x_std6string` (line 47).
- `0x80015D4C`: `__ct__Q25x_std6stringFPCc` (line 98).
- `0x80015ED8`: `assign__Q25x_std6stringFUic` (line 217).
- `0x80015FAC`: `x_data__Q25x_std6stringFv` (line 281).
- `0x80015FB4`: `x_resize__Q25x_std6stringFUi` (line 288).
- `0x80016020`: `resize__Q25x_std6stringFUic` (line 320).
- `0x8001609C`: `clear__Q25x_std6stringFv` (line 359).
- `0x80016130`: `__apl__Q25x_std6stringFPCc` (line 406).
- `0x800162C8`: `append__Q25x_std6stringFPCcUi` (line 526).
- `0x8001633C`: `append__Q25x_std6stringFUic` (line 561).
- `0x800166BC`: `swap__Q25x_std6stringFRQ25x_std6string` (line 821).

Direct call sites counted within this span (not runtime invocation counts):

- `fn_80032A3C`: 173 sites; example `0x80016CD0` in `fn_80016A8C` (line 1306).
- `fn_80032A14`: 144 sites; example `0x80016AA4` in `fn_80016A8C` (line 1153).
- `fn_800325F4`: 70 sites; example `0x80020978` in `fn_80020954` (line 12772).
- `fn_8001B308`: 43 sites; example `0x8001B668` in `fn_8001B5DC` (line 6789).
- `fn_80020A50`: 40 sites; example `0x80018668` in `fn_80018620` (line 3212).
- `fn_80020A18`: 40 sites; example `0x8001866C` in `fn_80018620` (line 3214).
- `fn_8003C3E8`: 39 sites; example `0x8001C73C` in `fn_8001C5C0` (line 8019).
- `fn_8003C258`: 37 sites; example `0x8001B638` in `fn_8001B5DC` (line 6775).

## 0x800FE04C

Source: `build/GJXP51/asm/auto_01_800FE04C_text.s`. Representative mapped functions (exact addresses):

- `0x800FE0A4`: `__dt__24CActorChannelConnectionsFv` (line 36).
- `0x800FED6C`: `__ct__17CActorSpecialtiesFv` (line 1052).
- `0x800FEDF0`: `__dt__17CActorSpecialtiesFv` (line 1090).
- `0x800FF850`: `__ct__12CActorTimersFv` (line 1863).
- `0x800FF974`: `__ct__16CActorUpdateInfoFv` (line 1956).
- `0x800FFA00`: `Update__9CAutoSpinFR6CActorfRC7vector3` (line 2001).
- `0x80100740`: `CBehaviours::Add` (line 2975).
- `0x80100948`: `Apply__16CBounceBehaviourCFR6CActorR6CActorRC10CCollisionRCQ216CBounceBehaviour8CDetails` (line 3132).
- `0x80101474`: `Bounce__16CBounceBehaviourFR6CActorR6CActorRC10CCollision` (line 3903).
- `0x801022DC`: `DoesDamageTo__16CDamageBehaviourCFRC6CActor` (line 4979).
- `0x8010DEA0`: `__dt__18CMachineConnectionFv` (line 18621).
- `0x80110200`: `CPrecisePathFollower::Start` (line 21166).

Direct call sites counted within this span (not runtime invocation counts):

- `x_sqrt__Ff`: 63 sites; example `0x800FFC1C` in `Update__9CAutoSpinFR6CActorfRC7vector3` (line 2148).
- `BuildAngles__15CSchizoRotationFRC10quaternion`: 51 sites; example `0x800FFAC4` in `Update__9CAutoSpinFR6CActorfRC7vector3` (line 2052).
- `fn_80116DA4`: 49 sites; example `0x80115CD0` in `fn_80115CAC` (line 27795).
- `AddPhysics__6CActorFv`: 40 sites; example `0x80101258` in `Apply__16CBounceBehaviourCFR6CActorR6CActorRC10CCollisionRCQ216CBounceBehaviour8CDetails` (line 3751).
- `x_ModAngle__Ff`: 40 sites; example `0x80103864` in `fn_80103418` (line 6594).
- `x_ModAngle2__Ff`: 37 sites; example `0x801003E0` in `Update__9CAutoSpinFR6CActorfRC7vector3` (line 2693).
- `__opP6CActor__Ct8safe_ptr1Z6CActor`: 36 sites; example `0x8010C8DC` in `fn_8010C8C4` (line 17162).
- `__rf__17safe_ptrCFv`: 33 sites; example `0x8010DFDC` in `fn_8010DFB4` (line 18712).

## 0x8020860C

Source: `build/GJXP51/asm/auto_01_8020860C_text.s`. Representative mapped functions (exact addresses):

- `0x80208F28`: `CHUD::Update` (line 704).
- `0x80208FE4`: `CHUD::AddSprite` (line 759).
- `0x8020C804`: `CLevel::AddActorInstancesFromType` (line 4739).
- `0x8020CBE4`: `CSimpleAnimation::Update` (line 5013).
- `0x8020D248`: `CSimpleAnimations::Reserve` (line 5464).
- `0x8020D7F0`: `CWaterMeshBaseResource::IsRealVertex` (line 5877).
- `0x80213BB0`: `MaintainVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFRC7vector3fff` (line 12853).
- `0x80213D3C`: `MaintainLookatVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFRC7vector3` (line 12961).
- `0x802150D0`: `CFreeFollowCameraBehavior::ZeroPreviousMovementsArray` (line 14280).
- `0x80215498`: `HaltMaintainingRelativeVector__25CFreeFollowCameraBehaviorFv` (line 14596).
- `0x802154BC`: `HaltMaintainingLookatRelativeVector__25CFreeFollowCameraBehaviorFv` (line 14610).
- `0x80218744`: `CShadowManager::SetShadowRenderTarget` (line 18083).

Direct call sites counted within this span (not runtime invocation counts):

- `__builtin_vec_delete`: 61 sites; example `0x80208664` in `fn_80208640` (line 36).
- `fn_80115E50`: 51 sites; example `0x8020F650` in `fn_8020F628` (line 8073).
- `__nw__FUiP23x_std_PlacementNewDummy`: 46 sites; example `0x80220EB0` in `fn_80220E64` (line 27419).
- `fn_80116DA4`: 42 sites; example `0x8020F1DC` in `fn_8020F154` (line 7771).
- `__opP6CActor__Ct8safe_ptr1Z6CActor`: 39 sites; example `0x8020EC44` in `fn_8020EB00` (line 7371).
- `__nwa__FUiPCci`: 37 sites; example `0x80208708` in `fn_802086D0` (line 88).
- `x_sqrt__Ff`: 30 sites; example `0x8020B710` in `fn_8020B668` (line 3433).
- `__builtin_delete`: 28 sites; example `0x80208690` in `fn_80208640` (line 49).

## 0x8022617C

Source: `build/GJXP51/asm/auto_01_8022617C_text.s`. Representative mapped functions (exact addresses):

- `0x80226318`: `"push_back__Q25x_std34vector<Ui,Q25x_std13allocator<Ui>>FRCUi"` (line 134).
- `0x80226548`: `"insert__Q25x_std64vector<P14CLevelFragment,Q25x_std28allocator<P14CLevelFragment>>FUiUiRCP14CLevelFragment"` (line 303).
- `0x80226890`: `"resize__Q25x_std64vector<P14CLevelFragment,Q25x_std28allocator<P14CLevelFragment>>FUiP14CLevelFragment"` (line 545).
- `0x802269B0`: `CDebugI::PrintToScreen_802269B0` (line 639).
- `0x80226DE0`: `"clear__Q25x_std86vector<26TResourceHandle<8x_bitmap>,Q25x_std39allocator<26TResourceHandle<8x_bitmap>>>Fv"` (line 952).
- `0x8022711C`: `"clear__Q25x_std108vector<37TResourceHandle<18CGeometryResources>,Q25x_std50allocator<37TResourceHandle<18CGeometryResources>>>Fv"` (line 1182).
- `0x80227458`: `"erase__Q25x_std116vector<41TResourceHandle<Q24Anim15CSkeletonStream>,Q25x_std54allocator<41TResourceHandle<Q24Anim15CSkeletonStream>>>FUiUi"` (line 1412).
- `0x802275A4`: `"__dt__Q25x_std34vector<Pv,Q25x_std13allocator<Pv>>Fv"` (line 1507).
- `0x80227F8C`: `"UnLoadResourcePakFile__27TResourceManager<8x_bitmap>FUi"` (line 2246).
- `0x802280EC`: `"UnLoadResourcePakFile__42TResourceManager<Q24Anim15CSkeletonStream>FUi"` (line 2348).
- `0x80228524`: `"reserve__Q25x_std34vector<Pv,Q25x_std13allocator<Pv>>FUi"` (line 2658).
- `0x80229814`: `"reserve__Q25x_std32vector<i,Q25x_std12allocator<i>>FUi"` (line 4027).

Direct call sites counted within this span (not runtime invocation counts):

- `__nw__FUiP23x_std_PlacementNewDummy`: 167 sites; example `0x802261F4` in `fn_802261B0` (line 46).
- `__builtin_vec_delete`: 141 sites; example `0x802263FC` in `fn_80226388` (line 200).
- `__dl__19CGameClassAllocatorPv`: 113 sites; example `0x8022B0E8` in `fn_8022B08C` (line 5984).
- `fn_80059D54`: 63 sites; example `0x8022B994` in `fn_8022B978` (line 6678).
- `Delete__Q25x_std6stringFv`: 60 sites; example `0x80227A70` in `fn_80227A18` (line 1863).
- `__builtin_delete`: 59 sites; example `0x8022640C` in `fn_80226388` (line 205).
- `__nwa__FUiPCci`: 59 sites; example `0x80226488` in `fn_80226424` (line 243).
- `ignore_arena_count__FRCUi`: 46 sites; example `0x80226BB4` in `fn_80226AF0` (line 797).

## 0x8014358C

Source: `build/GJXP51/asm/auto_01_8014358C_text.s`. Representative mapped functions (exact addresses):

- `0x80143898`: `GCNFreeSPUMemory__FP6VAGMEM` (line 225).
- `0x80143C14`: `PlatformReturnFreeAudioMem__Fv` (line 485).
- `0x80143DFC`: `RemoveInstance__23ItemInstancePairManagerFP13AudioInstance` (line 639).
- `0x80143E5C`: `ValidateObject__23ItemInstancePairManagerFP10ItemObject` (line 669).
- `0x80143EBC`: `FindItemObjectPtrByID__23ItemInstancePairManagerFi` (line 700).
- `0x80143F08`: `RemoveBaseItem__23ItemInstancePairManagerFib` (line 725).
- `0x80144098`: `LoadItemInfo__10ItemObjectFPvi` (line 848).
- `0x8014422C`: `LoadDigitalParms__10ItemObjectFPv` (line 966).
- `0x80144BBC`: `__dt__10ItemObjectFv` (line 1611).
- `0x80144C84`: `ReleaseDigitalParms__10ItemObjectFv` (line 1671).
- `0x80144D70`: `UnloadChildObjects__10ItemObjectFbb` (line 1741).
- `0x80145190`: `ReleaseDataMemory__10ItemObjectFv` (line 2040).

Direct call sites counted within this span (not runtime invocation counts):

- `x_memcpy_pointer`: 131 sites; example `0x801440C4` in `LoadItemInfo__10ItemObjectFPvi` (line 860).
- `fn_80032A3C`: 44 sites; example `0x80143A3C` in `fn_801439DC` (line 348).
- `fn_80032A14`: 43 sites; example `0x80143A18` in `fn_801439DC` (line 338).
- `x_memset__FPvii`: 34 sites; example `0x80143760` in `fn_80143708` (line 136).
- `LogWarning__5CGameFPCce`: 27 sites; example `0x80147E44` in `fn_80147D84` (line 5392).
- `__builtin_vec_delete`: 25 sites; example `0x80144C00` in `__dt__10ItemObjectFv` (line 1630).
- `x_strlen__FPCc`: 23 sites; example `0x80147AEC` in `fn_80147A80` (line 5115).
- `__nw__FUi`: 19 sites; example `0x801444D4` in `LoadDigitalParms__10ItemObjectFPv` (line 1151).

## 0x801236B8

Source: `build/GJXP51/asm/auto_01_801236B8_text.s`. Representative mapped functions (exact addresses):

- `0x8012457C`: `CFonts::__ct` (line 1046).
- `0x801259D0`: `Rendering::CBufferedLineSegmentVertexes::Render` (line 2450).
- `0x80125D6C`: `ApplyDistanceFogSettings__4CFogCFv` (line 2716).
- `0x8012623C`: `SetFlags__4CFogFUi` (line 3058).
- `0x801263FC`: `Apply__4CFogCFv` (line 3211).
- `0x801266B0`: `CActorInstanceValues::__ct` (line 3419).
- `0x80126810`: `CActorInstanceValues::SetValue` (line 3525).
- `0x8012692C`: `CActorInstanceValues::ResetValues` (line 3608).
- `0x80126A8C`: `__ct__9CTreeFileFPCv` (line 3707).
- `0x80126B40`: `FindFileByName__9CTreeFileCFPCc` (line 3759).
- `0x80126C00`: `RemoveActorNames__10CActorTreeFP6CActor` (line 3818).
- `0x80126D38`: `RemoveActor__10CActorTreeFP6CActor` (line 3915).

Direct call sites counted within this span (not runtime invocation counts):

- `x_printf__FPCce`: 49 sites; example `0x8012C2EC` in `fn_8012C2C8` (line 10138).
- `__rf__17safe_ptrCFv`: 42 sites; example `0x80128134` in `fn_801280FC` (line 5401).
- `fn_8013A098`: 37 sites; example `0x80136D30` in `fn_80136CD0` (line 22668).
- `fn_80125ACC`: 31 sites; example `0x801247C0` in `fn_80124704` (line 1213).
- `x_fprintf__FPUiPCce`: 31 sites; example `0x80136D7C` in `fn_80136CD0` (line 22687).
- `__builtin_delete`: 27 sites; example `0x8012463C` in `fn_801245C4` (line 1102).
- `fn_8012E68C`: 24 sites; example `0x801236F8` in `fn_801236B8` (line 26).
- `fn_8012E6E4`: 24 sites; example `0x80123930` in `fn_801236B8` (line 169).

## 0x800035AC

Source: `build/GJXP51/asm/auto_01_800035AC_text.s`. Representative mapped functions (exact addresses):

- `0x800035BC`: `gap_01_800035BC_text` (line 29).
- `0x80003E4C`: `gap_01_80003E4C_text` (line 685).
- `0x80004460`: `gap_01_80004460_text` (line 1101).
- `0x80004774`: `gap_01_80004774_text` (line 1326).
- `0x80004EEC`: `ENG_Activate__Fiiii` (line 1919).
- `0x80005FDC`: `ENG_GetActiveView__Fv` (line 3054).
- `0x80006130`: `ENG_Get2DClipArea` (line 3161).
- `0x80006184`: `ENG_SetRenderFlags` (line 3194).
- `0x80006188`: `CLevel::UpdateLevelLoad` (line 3199).
- `0x8000618C`: `ENG_SetGlobalAlpha__Ff` (line 3205).
- `0x80006228`: `ENG_GetResolution__FRiRi` (line 3253).
- `0x80006244`: `APP_Quitting` (line 3264).

Direct call sites counted within this span (not runtime invocation counts):

- `x_printf__FPCce`: 48 sites; example `0x80004F64` in `ENG_Activate__Fiiii` (line 1950).
- `MC_PRINT__FUcPce`: 18 sites; example `0x800085A4` in `fn_80008508` (line 5847).
- `x_GetTime__Fv`: 11 sites; example `0x80007EB4` in `fn_80007E90` (line 5316).
- `x_memcpy_pointer`: 10 sites; example `0x800053B8` in `fn_80005388` (line 2243).
- `fn_80008358`: 9 sites; example `0x80007020` in `fn_80006EF4` (line 4257).
- `fn_8000982C`: 8 sites; example `0x80008B14` in `fn_800089A8` (line 6234).
- `fn_80031814`: 7 sites; example `0x800037EC` in `fn_800036EC` (line 196).
- `fn_8000511C`: 7 sites; example `0x800052CC` in `fn_80005288` (line 2180).

## Interpretation and limits

The companion inventory is a useful set of mixed-subsystem leads. Named methods establish that a class family has code in a span; they do not establish ownership of the entire span. Direct-call counts support dependency triage but omit indirect calls. Full function lists, individual call-site addresses and symbolic data references are retained in `evidence/step-one-address-evidence.json`.

The inventory’s string/path claims, vtable associations, exact class-method counts and “zero external black boxes” claim are not established by this audit. They must not be used as confirmed prerequisites. In particular, allocation callbacks and generic allocation symbols require separate ownership/implementation checks.

Step one is complete as a reproducible map and evidence audit. Step two (indexing and implementing the selected string family) has not started.

Count discrepancy: the HAL span has 233 emitted assembly function labels versus 229 functions in the progress report. These counts use different inventories and are not interchangeable; retain 229 for progress reporting until the extra labels are reconciled. All other nine span counts agree.
