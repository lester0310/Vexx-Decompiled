// Vexx (GJXP51) - CLevel.cpp, back part: the small CLevel functions that retail emits after the static initializer
// Range: 0x80050620 - 0x80052340 (7456 bytes, 84 functions)

#include "game/level_tail_types.hpp"

struct Property;
struct TextFileParser;
struct Debug;
struct MaterialGroup;
struct Matrix4;
struct Region;
struct Collision;

struct DamageInfo {
    float amount;
    int kind;
    CActor* attacker;
    void* particle;
    int word16, word20;
    DamageInfo(float amount, int kind, const CActor* attacker, void* particle) __asm__("__11CDamageInfofiP6CActorP9CParticle");
};

struct PostProcessing {
    char pad0[64];
    CCamera* camera;                 // 64
    CLevel* level;                   // 68
};

struct VideoPlayer {
    char pad0[8];
    void (*finished)(void*);        // 8
    void* owner;                    // 12
    void Notify(void* target, void (*callback)(void*)) {
        finished = callback;
        owner = target;
    }
};

struct Fragment {
    CActor* actor;
    void* name;                     // 4
    void* nickName;                 // 8
};

struct DebugWatch { char pad0[40]; int renderProps; };

extern "C" {
extern vector3 XAxis, YAxis, ZAxis;
extern const float lbl_8025A494;            // 0.0f
extern char lbl_80309C16;                   // the CDebug object
extern const char lbl_8025A210[];
extern const Property m_MemberProperties__6CLevel;
extern const char lbl_8025A38C[], lbl_8025A3AC[];
extern DebugWatch Rendering__13DebugSettings;
extern MaterialManager* _g_pMaterialManager;
extern FogManager* _g_pFogManager;
extern PostProcessing* _s_pPostProcessing__15CPostProcessing;
extern void* g_pAlphaManager;                  // the alpha manager, defined in alpha_manager.cpp
extern CLevel* LevelThatLastInstalledHandlerForEndOfVideoStream;                 // the level that waits for the end of a video
extern VideoPlayer* g_pStreamingVideoManager;

void reserve__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUi(CLevelList<CActor*>*, int);
void reserve__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUi(CLevelList<int>*, int);
CSounds* __ct__7CSoundsFv(void*);
void __dt__7CSoundsFv(CSounds*, int);
int Reset__6CLevelFv(CLevel*);
ActorType* FindType__14CActorTypeListCFPCc(ActorTypeList*, const char*);
int AddActorInstances__6CLevelFPCcPC6CActor(CLevel*, const char*, const CActor*);
void CParticleContainer_EnableParticleSystem(CParticleContainer*);
void InitializeParticleSystem__18CParticleContainerFv(CParticleContainer*);               // CParticleContainer::InitializeParticleSystem
void SetLevel__16CRenderOptimizerFP6CLevel(CPropTree*, CLevel*);
void CProp_SetRenderPlacement(CProp*, CLevel*);
void CProp_RemoveRenderPlacement(CProp*, CLevel*);
void popProp(CLevelList<CProp*>*);
void push_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCP6CLevel(CLevelList<CLevel*>*, CLevel* const&);
CCamera** find_PP7CCamera_P7CCamera___5x_stdFPP7CCameraPP7CCameraRCP7CCamera(CCamera**, CCamera**, CCamera* const&);
void push_back__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__FRCP7CCamera(CLevelList<CCamera*>*, CCamera* const&);
void eraseCamera(CLevelList<CCamera*>*, CCamera**);
void clear__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__Fv(CLevelList<CCamera*>*);
CMicrophone** find_PP11CMicrophone_P11CMicrophone___5x_stdFPP11CMicrophonePP11CMicrophoneRCP11CMicrophone(CMicrophone**, CMicrophone**, CMicrophone* const&);
void push_back__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__FRCP11CMicrophone(CLevelList<CMicrophone*>*, CMicrophone* const&);
void eraseMicrophone(CLevelList<CMicrophone*>*, CMicrophone**);
void clear__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__Fv(CLevelList<CMicrophone*>*);
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
ActorTypeInfo* AddTypeInfoFromFile__14CActorTypeListFPCc(ActorTypeList*, const char*);
CActor* CreateActor__6CLevelCFPCcPCc(CLevel*, const char*, const char*);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
CActor* SpawnActor__6CLevelFP6CActorP6CActor(CLevel*, CActor*, CActor* parent);
void SetTrackingId__6CActorFPCv(CActor*, const void*);
char* GetDataFileName__5CGameCFPCcPc(Game*, const char*, char*);
char* DataFileName__5CGameCFPCc(Game*, const char*);
void AddReference__14CActorTypeInfoCFPC6CLevel(ActorTypeInfo*, const CLevel*);
CProp* __ct__5CPropFPC14CActorTypeInfo(void*, const ActorTypeInfo*);
void SetupProp__14CActorTypeInfoCFP5CProp(ActorTypeInfo*, CProp*);
void push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(CLevelList<CActor*>*, CActor* const&);
void clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(CLevelList<CActor*>*);         // clear
void Update__7CSoundsFP6CLevel(CSounds*, CLevel*);          // CSounds::Update
void Update__4CFogFf(void*);
void Update__18CPerformanceGroupsFf(CPerformanceGroups*, float);    // CPerformanceGroups::Update
int Update__13CGeneralClockFf(CGeneralClock*, float);      // CGeneralClock::Update
void TriggerClockEvents__6CLevelFPC17CGeneralClockTime(CLevel*, const ClockTime*); // CLevel::TriggerClockEvents
void RenderProps__16CRenderOptimizerCFR7CCamera(CPropTree*);
void CMaterialManager_DeferredPreRender(MaterialManager*);
int Flags__6CLevelCFv(const CLevel*);   // CLevel::Flags, the same code
void Push__13CAlphaManagerFv(void*);
void Pop__13CAlphaManagerFv(void*);
void Render__14CPortalManagerFR7CCamera(CPortalManager*, CCamera*);        // CPortalManager::Render
void CParticleContainer_Render(CParticleContainer*, int);
void TurnOnAllEffects__12CPostEffectsFv(CPostEffects*);             // CPostEffects::TurnOnAllEffects
void TurnOffAllEffects__12CPostEffectsFv(CPostEffects*);             // CPostEffects::TurnOffAllEffects
void StartRender__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::StartRender
void StopRender__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::StopRender
void StopRenderAfterOverlays__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::StopRenderAfterOverlays
void Display__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::Display
void DisplayAfterOverlays__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::DisplayAfterOverlays
void Clear__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::Clear
void GetViewToWorldMatrix__7CCameraCFR7matrix4(CCamera*, Matrix4*);
int FindRegions__6CLevelCFR23CQuickVector_P7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(const CLevel*, QuickVector<Region*>&, const vector3&, const void*, const CActor*);   // CLevel::FindRegions
Region* FirstFluidRegion__7CRegionFRC23CQuickVector_P7CRegion_(const QuickVector<Region*>&);   // CRegion::FirstFluidRegion
CActor* __ct__12CScreenShakeFfUiUiffffff(void*, float, unsigned int, unsigned int, float, float, float, float, float, float);
CActor* __ct__12CScreenFlashFffffffffPC7CCamera(void*, float, float, float, float, float, float, float, float, const CCamera*);
void ActivateRumble__6CLevelFffffRC7vector3(CLevel*, float, float, float, float, const vector3&);   // CLevel::ActivateRumble
void RumblePlay__13CInputManagerFiiff(int, int, float);          // CInputManager::RumblePlay
int GetProperty__15CTextFileParserFPvPC9CProperty(TextFileParser*, void*, const Property*);
String* __ct__Q25x_std6stringFPCc(String*, const char*);
void __as__Q25x_std6stringFPCc(void*, const char*);
void NormalizePath__5CGameFRQ25x_std6string(String*);
int FindFileName__18CPerformanceGroupsCFPCc(CPerformanceGroups*, const char*);   // CPerformanceGroups::FindFileName
void StopGroup__18CPerformanceGroupsFi(CPerformanceGroups*, int);          // CPerformanceGroups::StopPlaying
void push_back__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FRCQ26CLevel9CTaskInfo(void*, const CExpensiveTask&);
int FindNumberByNickName__15CLevelFragmentsCFPCc(CLevelFragments*, const char*);
Fragment* Add__15CLevelFragmentsFi(CLevelFragments*, int);
CActor* __ct__6CActorFv_800BA1C4(void*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
void SetActor__14CLevelFragmentFP6CActor(Fragment*, CActor*);
void SetUpdated__14CLevelFragmentFi(Fragment*, int);
void SetRendered__14CLevelFragmentFi(Fragment*, int);
CActor* __rf__17safe_ptrCFv(const ActorPtr*);
}
// Bodies that retail also inlines into other functions of this file.
inline void SpawnNow(CLevel* level, CActor* actor, CActor* parent) {
    if (actor) {
        AddActor__6CLevelFP6CActorP6CActor(level, actor, parent);
        actor->Initialize();
        if (!actor->Has(1024))
            actor->Start();
    }
}
inline void AddOneCamera(CLevel* level, CCamera* camera) {
    if (camera) {
        CLevelList<CCamera*>& cameras = level->m_cameras;
        if (find_PP7CCamera_P7CCamera___5x_stdFPP7CCameraPP7CCameraRCP7CCamera(cameras.first, cameras.last, camera) == cameras.last)
            push_back__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__FRCP7CCamera(&cameras, camera);
    }
}
inline void AddOneMicrophone(CLevel* level, CMicrophone* microphone) {
    if (microphone) {
        CLevelList<CMicrophone*>& microphones = level->m_microphones;
        if (find_PP11CMicrophone_P11CMicrophone___5x_stdFPP11CMicrophonePP11CMicrophoneRCP11CMicrophone(microphones.first, microphones.last, microphone) == microphones.last)
            push_back__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__FRCP11CMicrophone(&microphones, microphone);
    }
}
inline Region* FluidRegionAt(const CLevel* level, const vector3& position) {
    Region* buffer[40];
    QuickVector<Region*> regions(buffer, 40);
    Region* region = 0;
    if (FindRegions__6CLevelCFR23CQuickVector_P7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(level, regions, position, 0, 0) > 0)
        region = FirstFluidRegion__7CRegionFRC23CQuickVector_P7CRegion_(regions);
    return region;
}
inline void SendEvent(const ActorPtr& to, int event, const void* sender, const int& data) {
    __rf__17safe_ptrCFv(&to)->HandleEvent(event, sender, &data);
}
inline void SendFocus(const ActorPtr& to, int focused) { SendEvent(to, 25, 0, focused); }

extern "C" {
void PrepareForPlayerEntry__6CLevelFi() {}

// CLevel::Flags; retail shares the symbol with a camera getter that has the same code
// Name INFERRED (not recovered): describes what the code does.
int Flags__6CLevelCFv(const CLevel* level) { return level->m_properties.m_flags; }

void Print__6CLevelCFPCcii() {}

vector3* XAxis__6CLevelFv() { return &XAxis; }
vector3* YAxis__6CLevelFv() { return &YAxis; }
vector3* ZAxis__6CLevelFv() { return &ZAxis; }

void Initialize__6CLevelFv(CLevel* level) {
    reserve__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUi(&level->m_endingActors, 15);
    reserve__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUi(&level->m_standbyChildren, 10);
    level->m_hasNoParticles = 0;
    level->m_areParticlesEnabled = 0;
    level->m_areParticlesInitialized = 0;
    CSounds* sounds = __ct__7CSoundsFv(__nw__19CGameClassAllocatorUi(24));
    if (level->m_sounds)
        __dt__7CSoundsFv(level->m_sounds, 3);
    level->m_sounds = sounds;
    Reset__6CLevelFv(level);
}

void AddActorInstancesFromType__6CLevelFPCcPC6CActor(CLevel* level, const char* typeName, const CActor* parent) {
    ActorType* type = FindType__14CActorTypeListCFPCc(_g_Game->actorTypes, typeName);
    if (type) {
        for (int i = 0; i < type->files.Size(); ++i) {
            AddActorInstances__6CLevelFPCcPC6CActor(level, *type->files[i], parent);
            if (level->m_loadState == 10)
                return;
        }
    }
}

// CLevel::EnableParticleSystem
void EnableParticleSystem__6CLevelFv(CLevel* level) {
    if (!level->m_hasNoParticles && !level->m_areParticlesEnabled) {
        CParticleContainer_EnableParticleSystem(level->m_particles);
        level->m_areParticlesEnabled = 1;
    }
}

// CLevel::InitializeParticleSystem
void InitializeParticleSystem__6CLevelFv(CLevel* level) {
    if (!level->m_hasNoParticles && !level->m_areParticlesInitialized) {
        InitializeParticleSystem__18CParticleContainerFv(level->m_particles);
        level->m_areParticlesInitialized = 1;
    }
}

void CLevel_SetupProps(CLevel* level) {
    CLevelList<CProp*>& props = level->m_props;
    if (props.last > props.first) {
        SetLevel__16CRenderOptimizerFP6CLevel(level->m_propTree, level);
        CProp** end = props.last;
        for (CProp** it = props.first; it != end;) {
            CProp* prop = *it++;
            prop->Setup();
            CProp_SetRenderPlacement(prop, level);
        }
    }
}

void CLevel_SetupActor() {}

// CLevel::DeleteProps
void DeleteProps__6CLevelFv(CLevel* level) {
    while (!level->m_props.IsEmpty()) {
        CProp* prop = level->m_props.Back();
        popProp(&level->m_props);
        CProp_RemoveRenderPlacement(prop, level);
        delete prop;
    }
}

int CLevel_GetWorldLimits(const CLevel* level, vector3& low, vector3& high) {
    int found = 0;
    if (level->m_worldOctree) {
        found = 1;
        low = level->m_worldOctree->low;
        high = level->m_worldOctree->high;
    }
    return found;
}

// CLevel::AddChild
void AddChild__6CLevelFPCc(CLevel* level, const char* fileName) {
    CLevel* child = _g_Game->CreateLevel(0);
    Load__6CLevelFPCc(child, fileName);
    push_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCP6CLevel(&level->m_childLevels, child);
}

// CLevel::CameraCount
int CameraCount__6CLevelCFv(const CLevel* level) { return level->m_cameras.Size(); }

CCamera* Camera__6CLevelCFi(const CLevel* level, int index) {
    return index >= 0 && index < level->m_cameras.Size() ? level->m_cameras[index] : 0;
}

void CLevel_AddCamera(CLevel* level, CCamera* camera) { AddOneCamera(level, camera); }

int RemoveCamera__6CLevelPv(CLevel* level, CCamera* camera) {
    int removed = 0;
    if (camera) {
        CLevelList<CCamera*>& cameras = level->m_cameras;
        CCamera** found = find_PP7CCamera_P7CCamera___5x_stdFPP7CCameraPP7CCameraRCP7CCamera(cameras.first, cameras.last, camera);
        if (found != cameras.last) {
            removed = 1;
            eraseCamera(&cameras, found);
        }
    }
    return removed;
}

// CLevel::SetCamera by its PS2 position; the symbol table has another name
void CLevel_SetCamera(CLevel* level, CCamera* camera) {
    clear__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__Fv(&level->m_cameras);
    AddOneCamera(level, camera);
}

int MicrophoneCount__6CLevelCFv(const CLevel* level) { return level->m_microphones.Size(); }

CMicrophone* Microphone__6CLevelCFi(const CLevel* level, int index) {
    return index >= 0 && index < level->m_microphones.Size() ? level->m_microphones[index] : 0;
}

// CLevel::RemoveMicrophone
// Name INFERRED (not recovered): describes what the code does.
int RemoveMicrophone__6CLevelFP11CMicrophone(CLevel* level, CMicrophone* microphone) {
    int removed = 0;
    if (microphone) {
        CLevelList<CMicrophone*>& microphones = level->m_microphones;
        CMicrophone** found = find_PP11CMicrophone_P11CMicrophone___5x_stdFPP11CMicrophonePP11CMicrophoneRCP11CMicrophone(microphones.first, microphones.last, microphone);
        if (found != microphones.last) {
            removed = 1;
            eraseMicrophone(&microphones, found);
        }
    }
    return removed;
}

// CLevel::SetMicrophone
void SetMicrophone__6CLevelFP11CMicrophone(CLevel* level, CMicrophone* microphone) {
    clear__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__Fv(&level->m_microphones);
    AddOneMicrophone(level, microphone);
}

void LoadActorTypes__6CLevelFPCc(CLevel* level, const char* fileName) {
    if (fileName)
        Print__7CDebugIFiPCce(&lbl_80309C16, 0, lbl_8025A210, fileName);
    AddTypeInfoFromFile__14CActorTypeListFPCc(_g_Game->actorTypes, fileName);
}

void RemoveChildren__6CLevelFP6CActor(CLevel* level, CActor* parent) {
    for (CActor* child = parent->FirstChild(); child; child = child->next)
        RemoveActor__6CLevelFP6CActor(level, child);
}

void SpawnActor__6CLevelFPCvPCcPCcRC7vector3P6CActor(CLevel* level, const void* id, const char* type, const char* name,
                                                      const vector3& position, CActor* parent) {
    CActor* actor = CreateActor__6CLevelCFPCcPCc(level, type, name);
    if (actor) {
        SetPosition__6CActorFRC7vector3(actor, position);
        SetTrackingId__6CActorFPCv(actor, id);
    }
    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, parent);
}

CActor* SpawnActor__6CLevelFP6CActorP6CActor(CLevel* level, CActor* actor, CActor* parent) {
    SpawnNow(level, actor, parent);
    return actor;
}

CProp* CreateProp__6CLevelCFPCc(const CLevel* level, const char* fileName) {
    char path[260];
    CProp* prop = 0;
    GetDataFileName__5CGameCFPCcPc(_g_Game, fileName, path);
    ActorTypeInfo* type = (ActorTypeInfo*)FindType__14CActorTypeListCFPCc(_g_Game->actorTypes, path);
    if (!type)
        type = AddTypeInfoFromFile__14CActorTypeListFPCc(_g_Game->actorTypes, path);
    if (type && type->geometry) {
        AddReference__14CActorTypeInfoCFPC6CLevel(type, level);
        prop = __ct__5CPropFPC14CActorTypeInfo(__nw__19CGameClassAllocatorUi(104), type);
        SetupProp__14CActorTypeInfoCFP5CProp(type, prop);
    }
    return prop;
}

CActor* CreateActor__6CLevelCFPCcPCcPCc(const CLevel* level, const char* type, const char* name, const char* values) {
    return _g_Game->CreateActor(level, type, name, values);
}

void EndActor__6CLevelFP6CActor(CLevel* level, CActor* actor) {
    push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&level->m_endingActors, actor);
}

// CLevel::DoNotUpdate
void DoNotUpdate__6CLevelFv(CLevel* level) { level->m_updateTime = lbl_8025A494; }

void CLevel_UpdateIncrementalLoad() {}

// CLevel::DoNotUpdateActor
void DoNotUpdateActor__6CLevelFR6CActor(CLevel* level, CActor* actor) {
    if (actor->level == level) {
        actor->updateIndex = 0;
        actor->SetUpdating(0);
    }
}

// CLevel::UpdateSounds
void UpdateSounds__6CLevelFf(CLevel* level, float) {
    if (Exists(level->m_sounds))
        Update__7CSoundsFP6CLevel(level->m_sounds, level);
}

// CLevel::UpdateNavigationData
void UpdateNavigationData__6CLevelFf(CLevel* level, float) {
    if (Exists(level->m_navData))
        level->m_navData->Update(level);
}

// CLevel::UpdateFog
void UpdateFog__6CLevelFf(CLevel* level, float) { Update__4CFogFf(&level->m_properties.m_fog); }

// CLevel::UpdatePerformanceGroups
void UpdatePerformanceGroups__6CLevelFf(CLevel* level, float seconds) { Update__18CPerformanceGroupsFf(level->m_performances, seconds); }

// CLevel::UpdateClock
void UpdateClock__6CLevelFf(CLevel* level, float seconds) {
    ClockTime before = level->m_clock->time;
    if (Update__13CGeneralClockFf(level->m_clock, seconds * level->m_clockRate) > 1)
        TriggerClockEvents__6CLevelFPC17CGeneralClockTime(level, &before);
}

// CLevel::CleanUp
void CleanUp__6CLevelFv(CLevel* level) {
    for (unsigned int i = 0; i < level->m_endingActors.Count(); ++i) {
        CActor* actor = level->m_endingActors[i];
        RemoveActor__6CLevelFP6CActor(level, actor);
        delete actor;
    }
    clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(&level->m_endingActors);
    clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(&level->m_lastActors);
}

// CLevel::RenderProps
int RenderProps__6CLevelFP7CCamera(CLevel* level, CCamera* camera) {
    int rendered = 0;
    if (!level->m_props.IsEmpty() && camera && Rendering__13DebugSettings.renderProps) {
        rendered = 1;
        RenderProps__16CRenderOptimizerCFR7CCamera(level->m_propTree);
    }
    return rendered;
}

// CLevel::DoNotRenderActor
void DoNotRenderActor__6CLevelFR6CActor(CLevel*, CActor* actor) {
    actor->renderIndex = 0;
    actor->SetRendering(0);
}

// CLevel::RenderInPortalFirstActors
int RenderInPortalFirstActors__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(CLevel*, CActor**& it, QuickVector<CActor*>& actors) {
    int rendered = 0;
    CActor** end = actors.last;
    while (it != end) {
        if (!((*it)->order < 0))
            break;
        rendered = 1;
        (*it)->Render();
        ++it;
    }
    return rendered;
}

// CLevel::RenderInPortalActors
int RenderInPortalActors__6CLevelFR22CQuickVector_P6CActor_(CLevel*, QuickVector<CActor*>& actors) {
    int rendered = 0;
    CActor** end = actors.last;
    for (CActor** it = actors.first; it != end;) {
        CActor* actor = *it++;
        rendered = 1;
        actor->Render();
    }
    return rendered;
}

// CLevel::RenderInPortalLastActors
int RenderInPortalLastActors__6CLevelFRPP6CActorR22CQuickVector_P6CActor_(CLevel*, CActor**& it, QuickVector<CActor*>& actors) {
    int rendered = 0;
    CActor** end = actors.last;
    while (it != end) {
        rendered = 1;
        (*it)->Render();
        ++it;
    }
    return rendered;
}

void CLevel_BeginDeferredRender() { CMaterialManager_DeferredPreRender(_g_pMaterialManager); }

void StartNewDeferredRenderPhase__6CLevelFRi(CLevel*, int& pending) {
    if (pending) {
        _g_pMaterialManager->DeferredRender(1, 1);
        CMaterialManager_DeferredPreRender(_g_pMaterialManager);
    }
    pending = 0;
}

void EndDeferredRender__6CLevelFv() { _g_pMaterialManager->DeferredRender(1, 1); }

// CLevel::TurnOnFog
void TurnOnFog__6CLevelFv() {
    if (_g_pFogManager)
        _g_pFogManager->TurnOn();
}

// CLevel::TurnOffFog
void TurnOffFog__6CLevelFv() {
    if (_g_pFogManager)
        _g_pFogManager->TurnOff();
}

// CLevel::RenderFogPostEffect
void RenderFogPostEffect__6CLevelFP7CCamera(CLevel* level, CCamera* camera) {
    if (camera && camera->portalPass)
        return;
    if (_g_pFogManager && !(Flags__6CLevelCFv(level) & 2))
        _g_pFogManager->RenderPostEffect();
}

// CLevel::RenderDebugInfo
void RenderDebugInfo__6CLevelFP7CCamera() {}

// CLevel::RenderPortals
void RenderPortals__6CLevelFP7CCamera(CLevel* level, CCamera* camera) {
    if (camera) {
        if (g_pAlphaManager)
            Push__13CAlphaManagerFv(g_pAlphaManager);
        Render__14CPortalManagerFR7CCamera(level->m_portalManager, camera);
        if (g_pAlphaManager)
            Pop__13CAlphaManagerFv(g_pAlphaManager);
    }
}

// CLevel::RenderParticlesIfAppropriate
void RenderParticlesIfAppropriate__6CLevelFP7CCamera(CLevel* level, CCamera* camera) {
    int pass = camera ? camera->portalPass : 0;
    if (pass == 0 || pass == 3) {
        CMaterialManager_DeferredPreRender(_g_pMaterialManager);
        CParticleContainer_Render(level->m_particles, 1);
        _g_pMaterialManager->DeferredRender(1, 1);
    }
}

void CLevel_SetupPostRenderSpecialEffects(CLevel* level, CCamera* camera) {
    TurnOnAllEffects__12CPostEffectsFv(level->m_postEffects);
    _s_pPostProcessing__15CPostProcessing->camera = camera;
    _s_pPostProcessing__15CPostProcessing->level = level;
    StartRender__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing);
    Clear__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing);
}

void CLevel_FinishPostRenderSpecialEffects() {
    StopRender__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing);
    _s_pPostProcessing__15CPostProcessing->camera = 0;
    _s_pPostProcessing__15CPostProcessing->level = 0;
    Display__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing);
}

void CLevel_FinishPostRenderSpecialEffectsAfterOverlays(CLevel* level) {
    StopRenderAfterOverlays__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing);
    _s_pPostProcessing__15CPostProcessing->camera = 0;
    _s_pPostProcessing__15CPostProcessing->level = 0;
    DisplayAfterOverlays__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing);
    TurnOffAllEffects__12CPostEffectsFv(level->m_postEffects);
}

int CLevel_GetCurrentCameraMatrix(const CLevel* level, Matrix4* matrix) {
    CCamera* camera = level->m_renderCamera;
    int found = Exists(camera);
    if (found)
        GetViewToWorldMatrix__7CCameraCFR7matrix4(camera, matrix);
    return found;
}

// CLevel::EndRender
void EndRender__6CLevelFP7CCamera(CLevel*, CCamera* camera) {
    if (camera)
        camera->EndRender();
}

int FindClosestSolidCollisionOnScale__6CLevelCFR10CCollisionPC6CActorRC7vector3(const CLevel*, Collision&, const CActor*,
                                                                                const vector3&) {
    return 0;
}

Region* FluidRegionContaining__6CLevelCFRC7vector3(const CLevel* level, const vector3& position) {
    return FluidRegionAt(level, position);
}

// CLevel::IsInFluid
bool PointIsInFluid__6CLevelCFRC7vector3(const CLevel* level, const vector3& position) {
    return Exists(FluidRegionAt(level, position));
}

void HandleScaleCollisions__6CLevelFR6CActorRC7vector3iPC6CActor() {}

// CLevel::DamageActors
int DamageActors__6CLevelFPC6CActorRCfRCiiiiPC6CActor(CLevel* level, const CActor* attacker, const float& amount, const int& kinds, int damageOthers,
                int damageAttacker, int damageKind, const CActor* except) {
    int damaged = 0;
    for (DeepIteratorAll it(level->m_actors->First()); it.HasMore(); ++it) {
        CActor* actor = *it;
        if (except != actor && actor->IsAlive() && ((actor != attacker && damageOthers) || (actor == attacker && damageAttacker)) &&
            (kinds == 0 || actor->IsDamagedBy(kinds))) {
            DamageInfo damage(amount, damageKind, attacker, 0);
            actor->TakeDamage(damage, 1);
            damaged = 1;
        }
    }
    return damaged;
}

// CLevel::ActivateScreenShake
void ActivateScreenShake__6CLevelFfUiUifffRC7vector3fff(CLevel* level, float seconds, unsigned int kind, unsigned int axes, float limitX, float limitY, float speedX,
                 const vector3& position, float speedY, float nearScale, float farScale) {
    CActor* shake = __ct__12CScreenShakeFfUiUiffffff(__nw__FUi(696), seconds, kind, axes, limitX, limitY, speedX, speedY, nearScale, farScale);
    SetPosition__6CActorFRC7vector3(shake, position);
    SpawnNow(level, shake, 0);
}

// CLevel::ActivateScreenFlash
CActor* ActivateScreenFlash__6CLevelFffffffffRC7vector3PC7CCamera(CLevel* level, float a, float b, float c, float d, float e, float f, float g, float h,
                    const vector3& position, const CCamera* camera) {
    CActor* flash = __ct__12CScreenFlashFffffffffPC7CCamera(__nw__FUi(672), a, b, c, d, e, f, g, h, camera);
    SetPosition__6CActorFRC7vector3(flash, position);
    SpawnNow(level, flash, 0);
    return flash;
}

// CLevel::ActivateRumble at an actor
void ActivateRumble__6CLevelFffffP6CActor(CLevel* level, CActor* actor, float a, float b, float c, float d) {
    ActivateRumble__6CLevelFffffRC7vector3(level, a, b, c, d, actor->position);
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void ActivateRumble__6CLevelFiff(CLevel*, int player, float strength) {
    GameClock* clock = _g_Game->clock;
    if (!(clock->stopped & (1 << player)))
        RumblePlay__13CInputManagerFiiff(player, 0, clock->scale * clock->seconds * strength);
}

// CLevel::TriggerLinks
void TriggerLinks__6CLevelFsP6CActorPCv(CLevel* level, short link, CActor* sender, const void* data) {
    for (DeepIterator it(level->m_actors->First()); it.HasMore(); ++it)
        it.actor->HandleEvent(link, sender, data);
}

int PlayerCount__6CLevelCFv(const CLevel* level) { return level->m_players.Size(); }

CActor* Player__6CLevelCFi(const CLevel* level, int index) {
    CActor* player = 0;
    if (index >= 0 && index < level->m_players.Size())
        player = level->m_players[index];
    return player;
}

// CLevel::ParseProperty
int ParseProperty__6CLevelFR15CTextFileParser(CLevel* level, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, level, &m_MemberProperties__6CLevel))
        parsed = 1;
    return parsed;
}

void SetDeity__6CLevelFP6CDeity(CLevel* level, CDeity* deity) {
    if (deity && level->m_deity)
        LogWarning__5CGameFPCce(_g_Game, lbl_8025A38C);
    level->m_deity = deity;
}

// CLevel::StopPerformanceGroup
void StopPerformanceGroup__6CLevelFPCc(CLevel* level, const char* fileName) {
    CPerformanceGroups* performances = level->m_performances;
    String path(DataFileName__5CGameCFPCc(_g_Game, fileName));
    NormalizePath__5CGameFRQ25x_std6string(&path);
    int index = FindFileName__18CPerformanceGroupsCFPCc(performances, path.data);
    if (index < 0)
        LogWarning__5CGameFPCce(_g_Game, lbl_8025A3AC, fileName);
    else
        StopGroup__18CPerformanceGroupsFi(performances, index);
}

// CLevel::IsEmpty
bool IsEmpty__6CLevelCFv(const CLevel* level) {
    return level->m_actors->count == 0 && level->m_actorMakers.IsEmpty();
}

// CLevel::ActivateTimeWarp
void ActivateTimeWarp__6CLevelFfff(CLevel* level, float warp, float duration, float ramp) {
    level->m_timeWarp = warp;
    level->m_timeWarpDuration = duration;
    level->m_timeWarpRamp = ramp;
}

void CLevel_SetClock(CLevel* level, CGeneralClock* clock) {
    __builtin_delete(level->m_clock);
    level->m_clock = clock;
}

// CLevel::AddExpensiveTask
void AddExpensiveTask__6CLevelFP11CSimpleTaskiP6CActor(CLevel* level, SimpleTask* task, int ownsTask, CActor* owner) {
    push_back__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FRCQ26CLevel9CTaskInfo(&level->m_expensiveTasks, CExpensiveTask(task, ownsTask, owner));
}

// HandleEndOfVideoStream
void HandleEndOfVideoStream__FPv(void* owner) {
    CLevel* level = (CLevel*)owner;
    if (level && level == LevelThatLastInstalledHandlerForEndOfVideoStream)
        level->HandleEndOfVideoStream();
}

// CLevel::SetHandlerForEndOfVideoStream
void SetHandlerForEndOfVideoStream__6CLevelFv(CLevel* level) {
    if (g_pStreamingVideoManager) {
        LevelThatLastInstalledHandlerForEndOfVideoStream = level;
        g_pStreamingVideoManager->Notify(level, HandleEndOfVideoStream__FPv);
    }
}

// CLevel::SetCurrentFragmentNumber
void SetCurrentFragmentNumber__6CLevelFi(CLevel* level, int number) {
    level->m_fragmentNumber = number;
    level->m_fragment = number ? level->m_fragments->Get(number) : 0;
}

int AddFragment__6CLevelFP6CActorPCcPCci(CLevel* level, CActor* actor, const char* nickName, const char* name, int active) {
    int number = FindNumberByNickName__15CLevelFragmentsCFPCc(level->m_fragments, nickName);
    if (number == 0) {
        number = level->m_fragments->Size() + 1;
        Fragment* fragment = Add__15CLevelFragmentsFi(level->m_fragments, number);
        if (!actor) {
            actor = __ct__6CActorFv_800BA1C4(__nw__FUi(616));
            AddActor__6CLevelFP6CActorP6CActor(level, actor, 0);
        }
        actor->state |= 0x2080;
        AddPublicSetting__6CActorFQ26CActor17PublicSettingType(actor, 0x80000);
        __as__Q25x_std6stringFPCc(&fragment->nickName, nickName);
        SetActor__14CLevelFragmentFP6CActor(fragment, actor);
        __as__Q25x_std6stringFPCc(&fragment->name, name);
        SetUpdated__14CLevelFragmentFi(fragment, active);
        SetRendered__14CLevelFragmentFi(fragment, active);
    }
    return number;
}

// CLevel::SetFingeredActor
void SetFingeredActor__6CLevelFiP6CActor(CLevel* level, int finger, CActor* actor) { reinterpret_cast<ActorPtr*>(level->m_fingeredActors)[finger].link(actor); }

// CLevel::SetFocus of the first focus
void SetFocus__6CLevelFP6CActori(CLevel* level, CActor* actor, int notify) {
    ActorPtr& focus = Pointer(level->m_focus[0]);
    ActorPtr& previous = Pointer(level->m_previousFocus[0]);
    previous = focus;
    focus.link(actor);
    if (notify) {
        if (previous.Exists())
            SendFocus(previous, 0);
        if (focus.Exists() && actor == focus)
            SendFocus(focus, 1);
    }
}
}
