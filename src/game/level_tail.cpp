// Vexx (GJXP51) - Level.cpp, back part: the small CLevel functions that retail emits after the static initializer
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
    Camera* camera;                 // 64
    Level* level;                   // 68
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
extern Vector3 XAxis, YAxis, ZAxis;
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
extern Level* LevelThatLastInstalledHandlerForEndOfVideoStream;                 // the level that waits for the end of a video
extern VideoPlayer* g_pStreamingVideoManager;

void reserve__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUi(Vector<CActor*>*, int);
void reserve__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUi(Vector<int>*, int);
Sounds* __ct__7CSoundsFv(void*);
void __dt__7CSoundsFv(Sounds*, int);
int Reset__6CLevelFv(Level*);
ActorType* FindType__14CActorTypeListCFPCc(ActorTypeList*, const char*);
int AddActorInstances__6CLevelFPCcPC6CActor(Level*, const char*, const CActor*);
void CParticleContainer_EnableParticleSystem(Particles*);
void InitializeParticleSystem__18CParticleContainerFv(Particles*);               // CParticleContainer::InitializeParticleSystem
void fn_800EC3FC(PropTree*, Level*);
void CProp_SetRenderPlacement(Prop*, Level*);
void CProp_RemoveRenderPlacement(Prop*, Level*);
void popProp(Vector<Prop*>*);
void push_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCP6CLevel(Vector<Level*>*, Level* const&);
Camera** fn_8022617C(Camera**, Camera**, Camera* const&);
void fn_802261B0(Vector<Camera*>*, Camera* const&);
void eraseCamera(Vector<Camera*>*, Camera**);
void clear__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__Fv(Vector<Camera*>*);
Microphone** fn_80225C54(Microphone**, Microphone**, Microphone* const&);
void fn_80225C88(Vector<Microphone*>*, Microphone* const&);
void eraseMicrophone(Vector<Microphone*>*, Microphone**);
void clear__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__Fv(Vector<Microphone*>*);
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
ActorTypeInfo* AddTypeInfoFromFile__14CActorTypeListFPCc(ActorTypeList*, const char*);
CActor* CreateActor__6CLevelCFPCcPCc(Level*, const char*, const char*);
void SetPosition__6CActorFRC7vector3(CActor*, const Vector3&);
CActor* SpawnActor__6CLevelFP6CActorP6CActor(Level*, CActor*, CActor* parent);
void SetTrackingId__6CActorFPCv(CActor*, const void*);
char* GetDataFileName__5CGameCFPCcPc(Game*, const char*, char*);
char* DataFileName__5CGameCFPCc(Game*, const char*);
void AddReference__14CActorTypeInfoCFPC6CLevel(ActorTypeInfo*, const Level*);
Prop* __ct__5CPropFPC14CActorTypeInfo(void*, const ActorTypeInfo*);
void SetupProp__14CActorTypeInfoCFP5CProp(ActorTypeInfo*, Prop*);
void push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(Vector<CActor*>*, CActor* const&);
void clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(Vector<CActor*>*);         // clear
void Update__7CSoundsFP6CLevel(Sounds*, Level*);          // CSounds::Update
void Update__4CFogFf(void*);
void Update__18CPerformanceGroupsFf(PerformanceGroups*, float);    // CPerformanceGroups::Update
int Update__13CGeneralClockFf(GeneralClock*, float);      // CGeneralClock::Update
void TriggerClockEvents__6CLevelFPC17CGeneralClockTime(Level*, const ClockTime*); // CLevel::TriggerClockEvents
void RenderProps__16CRenderOptimizerCFR7CCamera(PropTree*);
void CMaterialManager_DeferredPreRender(MaterialManager*);
int FollowBehavior__13CJinxedCameraCFv(const Level*);   // CLevel::Flags, the same code
void fn_800F3DD0(void*);
void fn_800F3E14(void*);
void Render__14CPortalManagerFR7CCamera(Portals*, Camera*);        // CPortalManager::Render
void CParticleContainer_Render(Particles*, int);
void TurnOnAllEffects__12CPostEffectsFv(PostEffects*);             // CPostEffects::TurnOnAllEffects
void TurnOffAllEffects__12CPostEffectsFv(PostEffects*);             // CPostEffects::TurnOffAllEffects
void StartRender__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::StartRender
void StopRender__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::StopRender
void StopRenderAfterOverlays__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::StopRenderAfterOverlays
void Display__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::Display
void DisplayAfterOverlays__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::DisplayAfterOverlays
void Clear__15CPostProcessingFv(PostProcessing*);          // CPostProcessing::Clear
void fn_800DDB60(Camera*, Matrix4*);
int FindRegions__6CLevelCFR23CQuickVector_P7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(const Level*, QuickVector<Region*>&, const Vector3&, const void*, const CActor*);   // CLevel::FindRegions
Region* FirstFluidRegion__7CRegionFRC23CQuickVector_P7CRegion_(const QuickVector<Region*>&);   // CRegion::FirstFluidRegion
CActor* __ct__12CScreenShakeFfUiUiffffff(void*, float, unsigned int, unsigned int, float, float, float, float, float, float);
CActor* __ct__12CScreenFlashFffffffffPC7CCamera(void*, float, float, float, float, float, float, float, float, const Camera*);
void ActivateRumble__6CLevelFffffRC7vector3(Level*, float, float, float, float, const Vector3&);   // CLevel::ActivateRumble
void fn_8008646C(int, int, float);          // CInputManager::RumblePlay
int GetProperty__15CTextFileParserFPvPC9CProperty(TextFileParser*, void*, const Property*);
String* __ct__Q25x_std6stringFPCc(String*, const char*);
void __as__Q25x_std6stringFPCc(void*, const char*);
void NormalizePath__5CGameFRQ25x_std6string(String*);
int FindFileName__18CPerformanceGroupsCFPCc(PerformanceGroups*, const char*);   // CPerformanceGroups::FindFileName
void fn_8007A600(PerformanceGroups*, int);          // CPerformanceGroups::StopPlaying
void push_back__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FRCQ26CLevel9CTaskInfo(void*, const ExpensiveTask&);
int FindNumberByNickName__15CLevelFragmentsCFPCc(FragmentList*, const char*);
Fragment* Add__15CLevelFragmentsFi(FragmentList*, int);
CActor* __ct__6CActorFv_800BA1C4(void*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
void SetActor__14CLevelFragmentFP6CActor(Fragment*, CActor*);
void SetUpdated__14CLevelFragmentFi(Fragment*, int);
void SetRendered__14CLevelFragmentFi(Fragment*, int);
CActor* __rf__17safe_ptrCFv(const ActorPtr*);
}
// Bodies that retail also inlines into other functions of this file.
inline void SpawnNow(Level* level, CActor* actor, CActor* parent) {
    if (actor) {
        AddActor__6CLevelFP6CActorP6CActor(level, actor, parent);
        actor->Initialize();
        if (!actor->Has(1024))
            actor->Start();
    }
}
inline void AddOneCamera(Level* level, Camera* camera) {
    if (camera) {
        Vector<Camera*>& cameras = level->cameras;
        if (fn_8022617C(cameras.first, cameras.last, camera) == cameras.last)
            fn_802261B0(&cameras, camera);
    }
}
inline void AddOneMicrophone(Level* level, Microphone* microphone) {
    if (microphone) {
        Vector<Microphone*>& microphones = level->microphones;
        if (fn_80225C54(microphones.first, microphones.last, microphone) == microphones.last)
            fn_80225C88(&microphones, microphone);
    }
}
inline Region* FluidRegionAt(const Level* level, const Vector3& position) {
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
int FollowBehavior__13CJinxedCameraCFv(const Level* level) { return level->settings.flags; }

void Print__6CLevelCFPCcii() {}

Vector3* XAxis__6CLevelFv() { return &XAxis; }
Vector3* YAxis__6CLevelFv() { return &YAxis; }
Vector3* ZAxis__6CLevelFv() { return &ZAxis; }

void fn_80050654(Level* level) {
    reserve__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUi(&level->endingActors, 15);
    reserve__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUi(&level->standbyChildren, 10);
    level->noParticles = 0;
    level->particlesEnabled = 0;
    level->particlesInitialized = 0;
    Sounds* sounds = __ct__7CSoundsFv(__nw__19CGameClassAllocatorUi(24));
    if (level->sounds)
        __dt__7CSoundsFv(level->sounds, 3);
    level->sounds = sounds;
    Reset__6CLevelFv(level);
}

void AddActorInstancesFromType__6CLevelFPCcPC6CActor(Level* level, const char* typeName, const CActor* parent) {
    ActorType* type = FindType__14CActorTypeListCFPCc(_g_Game->actorTypes, typeName);
    if (type) {
        for (int i = 0; i < type->files.Size(); ++i) {
            AddActorInstances__6CLevelFPCcPC6CActor(level, *type->files[i], parent);
            if (level->loadState == 10)
                return;
        }
    }
}

// CLevel::EnableParticleSystem
void EnableParticleSystem__6CLevelFv(Level* level) {
    if (!level->noParticles && !level->particlesEnabled) {
        CParticleContainer_EnableParticleSystem(level->particles);
        level->particlesEnabled = 1;
    }
}

// CLevel::InitializeParticleSystem
void InitializeParticleSystem__6CLevelFv(Level* level) {
    if (!level->noParticles && !level->particlesInitialized) {
        InitializeParticleSystem__18CParticleContainerFv(level->particles);
        level->particlesInitialized = 1;
    }
}

void CLevel_SetupProps(Level* level) {
    Vector<Prop*>& props = level->props;
    if (props.last > props.first) {
        fn_800EC3FC(level->propTree, level);
        Prop** end = props.last;
        for (Prop** it = props.first; it != end;) {
            Prop* prop = *it++;
            prop->Setup();
            CProp_SetRenderPlacement(prop, level);
        }
    }
}

void CLevel_SetupActor() {}

// CLevel::DeleteProps
void DeleteProps__6CLevelFv(Level* level) {
    while (!level->props.IsEmpty()) {
        Prop* prop = level->props.Back();
        popProp(&level->props);
        CProp_RemoveRenderPlacement(prop, level);
        delete prop;
    }
}

int CLevel_GetWorldLimits(const Level* level, Vector3& low, Vector3& high) {
    int found = 0;
    if (level->limits) {
        found = 1;
        low = level->limits->low;
        high = level->limits->high;
    }
    return found;
}

// CLevel::AddChild
void AddChild__6CLevelFPCc(Level* level, const char* fileName) {
    Level* child = _g_Game->CreateLevel(0);
    Load__6CLevelFPCc(child, fileName);
    push_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCP6CLevel(&level->childLevels, child);
}

// CLevel::CameraCount
int CameraCount__6CLevelCFv(const Level* level) { return level->cameras.Size(); }

Camera* Camera__6CLevelCFi(const Level* level, int index) {
    return index >= 0 && index < level->cameras.Size() ? level->cameras[index] : 0;
}

void CLevel_AddCamera(Level* level, Camera* camera) { AddOneCamera(level, camera); }

int RemoveCamera__6CLevelPv(Level* level, Camera* camera) {
    int removed = 0;
    if (camera) {
        Vector<Camera*>& cameras = level->cameras;
        Camera** found = fn_8022617C(cameras.first, cameras.last, camera);
        if (found != cameras.last) {
            removed = 1;
            eraseCamera(&cameras, found);
        }
    }
    return removed;
}

// CLevel::SetCamera by its PS2 position; the symbol table has another name
void CLevel_AddMicrophone(Level* level, Camera* camera) {
    clear__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__Fv(&level->cameras);
    AddOneCamera(level, camera);
}

int MicrophoneCount__6CLevelCFv(const Level* level) { return level->microphones.Size(); }

Microphone* Microphone__6CLevelCFi(const Level* level, int index) {
    return index >= 0 && index < level->microphones.Size() ? level->microphones[index] : 0;
}

// CLevel::RemoveMicrophone
int fn_80050BD4(Level* level, Microphone* microphone) {
    int removed = 0;
    if (microphone) {
        Vector<Microphone*>& microphones = level->microphones;
        Microphone** found = fn_80225C54(microphones.first, microphones.last, microphone);
        if (found != microphones.last) {
            removed = 1;
            eraseMicrophone(&microphones, found);
        }
    }
    return removed;
}

// CLevel::SetMicrophone
void SetMicrophone__6CLevelFP11CMicrophone(Level* level, Microphone* microphone) {
    clear__Q25x_std58vector_P11CMicrophone_Q25x_std25allocator_P11CMicrophone__Fv(&level->microphones);
    AddOneMicrophone(level, microphone);
}

void LoadActorTypes__6CLevelFPCc(Level* level, const char* fileName) {
    if (fileName)
        Print__7CDebugIFiPCce(&lbl_80309C16, 0, lbl_8025A210, fileName);
    AddTypeInfoFromFile__14CActorTypeListFPCc(_g_Game->actorTypes, fileName);
}

void RemoveChildren__6CLevelFP6CActor(Level* level, CActor* parent) {
    for (CActor* child = parent->FirstChild(); child; child = child->next)
        RemoveActor__6CLevelFP6CActor(level, child);
}

void SpawnActor__6CLevelFPCvPCcPCcRC7vector3P6CActor(Level* level, const void* id, const char* type, const char* name,
                                                      const Vector3& position, CActor* parent) {
    CActor* actor = CreateActor__6CLevelCFPCcPCc(level, type, name);
    if (actor) {
        SetPosition__6CActorFRC7vector3(actor, position);
        SetTrackingId__6CActorFPCv(actor, id);
    }
    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, parent);
}

CActor* SpawnActor__6CLevelFP6CActorP6CActor(Level* level, CActor* actor, CActor* parent) {
    SpawnNow(level, actor, parent);
    return actor;
}

Prop* CreateProp__6CLevelCFPCc(const Level* level, const char* fileName) {
    char path[260];
    Prop* prop = 0;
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

CActor* CreateActor__6CLevelCFPCcPCcPCc(const Level* level, const char* type, const char* name, const char* values) {
    return _g_Game->CreateActor(level, type, name, values);
}

void EndActor__6CLevelFP6CActor(Level* level, CActor* actor) {
    push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&level->endingActors, actor);
}

// CLevel::DoNotUpdate
void DoNotUpdate__6CLevelFv(Level* level) { level->updateTime = lbl_8025A494; }

void CLevel_UpdateIncrementalLoad() {}

// CLevel::DoNotUpdateActor
void fn_80050F94(Level* level, CActor* actor) {
    if (actor->level == level) {
        actor->updateIndex = 0;
        actor->SetUpdating(0);
    }
}

// CLevel::UpdateSounds
void UpdateSounds__6CLevelFf(Level* level, float) {
    if (Exists(level->sounds))
        Update__7CSoundsFP6CLevel(level->sounds, level);
}

// CLevel::UpdateNavigationData
void UpdateNavigationData__6CLevelFf(Level* level, float) {
    if (Exists(level->navigation))
        level->navigation->Update(level);
}

// CLevel::UpdateFog
void fn_80051078(Level* level, float) { Update__4CFogFf(&level->settings.fog); }

// CLevel::UpdatePerformanceGroups
void fn_8005109C(Level* level, float seconds) { Update__18CPerformanceGroupsFf(level->performances, seconds); }

// CLevel::UpdateClock
void UpdateClock__6CLevelFf(Level* level, float seconds) {
    ClockTime before = level->clock->time;
    if (Update__13CGeneralClockFf(level->clock, seconds * level->clockRate) > 1)
        TriggerClockEvents__6CLevelFPC17CGeneralClockTime(level, &before);
}

// CLevel::CleanUp
void fn_80051134(Level* level) {
    for (unsigned int i = 0; i < level->endingActors.Count(); ++i) {
        CActor* actor = level->endingActors[i];
        RemoveActor__6CLevelFP6CActor(level, actor);
        delete actor;
    }
    clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(&level->endingActors);
    clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(&level->lateActors);
}

// CLevel::RenderProps
int RenderProps__6CLevelFP7CCamera(Level* level, Camera* camera) {
    int rendered = 0;
    if (!level->props.IsEmpty() && camera && Rendering__13DebugSettings.renderProps) {
        rendered = 1;
        RenderProps__16CRenderOptimizerCFR7CCamera(level->propTree);
    }
    return rendered;
}

// CLevel::DoNotRenderActor
void fn_8005124C(Level*, CActor* actor) {
    actor->renderIndex = 0;
    actor->SetRendering(0);
}

// CLevel::RenderInPortalFirstActors
int fn_80051290(Level*, CActor**& it, QuickVector<CActor*>& actors) {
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
int fn_80051328(Level*, QuickVector<CActor*>& actors) {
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
int fn_80051390(Level*, CActor**& it, QuickVector<CActor*>& actors) {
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

void fn_80051430(Level*, int& pending) {
    if (pending) {
        _g_pMaterialManager->DeferredRender(1, 1);
        CMaterialManager_DeferredPreRender(_g_pMaterialManager);
    }
    pending = 0;
}

void fn_8005149C() { _g_pMaterialManager->DeferredRender(1, 1); }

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
void RenderFogPostEffect__6CLevelFP7CCamera(Level* level, Camera* camera) {
    if (camera && camera->portalPass)
        return;
    if (_g_pFogManager && !(FollowBehavior__13CJinxedCameraCFv(level) & 2))
        _g_pFogManager->RenderPostEffect();
}

// CLevel::RenderDebugInfo
void RenderDebugInfo__6CLevelFP7CCamera() {}

// CLevel::RenderPortals
void RenderPortals__6CLevelFP7CCamera(Level* level, Camera* camera) {
    if (camera) {
        if (g_pAlphaManager)
            fn_800F3DD0(g_pAlphaManager);
        Render__14CPortalManagerFR7CCamera(level->portals, camera);
        if (g_pAlphaManager)
            fn_800F3E14(g_pAlphaManager);
    }
}

// CLevel::RenderParticlesIfAppropriate
void RenderParticlesIfAppropriate__6CLevelFP7CCamera(Level* level, Camera* camera) {
    int pass = camera ? camera->portalPass : 0;
    if (pass == 0 || pass == 3) {
        CMaterialManager_DeferredPreRender(_g_pMaterialManager);
        CParticleContainer_Render(level->particles, 1);
        _g_pMaterialManager->DeferredRender(1, 1);
    }
}

void CLevel_SetupPostRenderSpecialEffects(Level* level, Camera* camera) {
    TurnOnAllEffects__12CPostEffectsFv(level->postEffects);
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

void CLevel_FinishPostRenderSpecialEffectsAfterOverlays(Level* level) {
    StopRenderAfterOverlays__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing);
    _s_pPostProcessing__15CPostProcessing->camera = 0;
    _s_pPostProcessing__15CPostProcessing->level = 0;
    DisplayAfterOverlays__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing);
    TurnOffAllEffects__12CPostEffectsFv(level->postEffects);
}

int CLevel_GetCurrentCameraMatrix(const Level* level, Matrix4* matrix) {
    Camera* camera = level->currentCamera;
    int found = Exists(camera);
    if (found)
        fn_800DDB60(camera, matrix);
    return found;
}

// CLevel::EndRender
void EndRender__6CLevelFP7CCamera(Level*, Camera* camera) {
    if (camera)
        camera->EndRender();
}

int FindClosestSolidCollisionOnScale__6CLevelCFR10CCollisionPC6CActorRC7vector3(const Level*, Collision&, const CActor*,
                                                                                const Vector3&) {
    return 0;
}

Region* FluidRegionContaining__6CLevelCFRC7vector3(const Level* level, const Vector3& position) {
    return FluidRegionAt(level, position);
}

// CLevel::IsInFluid
bool fn_800518A4(const Level* level, const Vector3& position) {
    return Exists(FluidRegionAt(level, position));
}

void HandleScaleCollisions__6CLevelFR6CActorRC7vector3iPC6CActor() {}

// CLevel::DamageActors
int DamageActors__6CLevelFPC6CActorRCfRCiiiiPC6CActor(Level* level, const CActor* attacker, const float& amount, const int& kinds, int damageOthers,
                int damageAttacker, int damageKind, const CActor* except) {
    int damaged = 0;
    for (DeepIteratorAll it(level->actors->First()); it.HasMore(); ++it) {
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
void ActivateScreenShake__6CLevelFfUiUifffRC7vector3fff(Level* level, float seconds, unsigned int kind, unsigned int axes, float limitX, float limitY, float speedX,
                 const Vector3& position, float speedY, float nearScale, float farScale) {
    CActor* shake = __ct__12CScreenShakeFfUiUiffffff(__nw__FUi(696), seconds, kind, axes, limitX, limitY, speedX, speedY, nearScale, farScale);
    SetPosition__6CActorFRC7vector3(shake, position);
    SpawnNow(level, shake, 0);
}

// CLevel::ActivateScreenFlash
CActor* ActivateScreenFlash__6CLevelFffffffffRC7vector3PC7CCamera(Level* level, float a, float b, float c, float d, float e, float f, float g, float h,
                    const Vector3& position, const Camera* camera) {
    CActor* flash = __ct__12CScreenFlashFffffffffPC7CCamera(__nw__FUi(672), a, b, c, d, e, f, g, h, camera);
    SetPosition__6CActorFRC7vector3(flash, position);
    SpawnNow(level, flash, 0);
    return flash;
}

// CLevel::ActivateRumble at an actor
void fn_80051CA0(Level* level, CActor* actor, float a, float b, float c, float d) {
    ActivateRumble__6CLevelFffffRC7vector3(level, a, b, c, d, actor->position);
}

void fn_80051CC4(Level*, int player, float strength) {
    GameClock* clock = _g_Game->clock;
    if (!(clock->stopped & (1 << player)))
        fn_8008646C(player, 0, clock->scale * clock->seconds * strength);
}

// CLevel::TriggerLinks
void TriggerLinks__6CLevelFsP6CActorPCv(Level* level, short link, CActor* sender, const void* data) {
    for (DeepIterator it(level->actors->First()); it.HasMore(); ++it)
        it.actor->HandleEvent(link, sender, data);
}

int PlayerCount__6CLevelCFv(const Level* level) { return level->players.Size(); }

CActor* Player__6CLevelCFi(const Level* level, int index) {
    CActor* player = 0;
    if (index >= 0 && index < level->players.Size())
        player = level->players[index];
    return player;
}

// CLevel::ParseProperty
int ParseProperty__6CLevelFR15CTextFileParser(Level* level, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, level, &m_MemberProperties__6CLevel))
        parsed = 1;
    return parsed;
}

void SetDeity__6CLevelFP6CDeity(Level* level, Deity* deity) {
    if (deity && level->deity)
        LogWarning__5CGameFPCce(_g_Game, lbl_8025A38C);
    level->deity = deity;
}

// CLevel::StopPerformanceGroup
void StopPerformanceGroup__6CLevelFPCc(Level* level, const char* fileName) {
    PerformanceGroups* performances = level->performances;
    String path(DataFileName__5CGameCFPCc(_g_Game, fileName));
    NormalizePath__5CGameFRQ25x_std6string(&path);
    int index = FindFileName__18CPerformanceGroupsCFPCc(performances, path.data);
    if (index < 0)
        LogWarning__5CGameFPCce(_g_Game, lbl_8025A3AC, fileName);
    else
        fn_8007A600(performances, index);
}

// CLevel::IsEmpty
bool IsEmpty__6CLevelCFv(const Level* level) {
    return level->actors->count == 0 && level->actorMakers.IsEmpty();
}

// CLevel::ActivateTimeWarp
void ActivateTimeWarp__6CLevelFfff(Level* level, float warp, float duration, float ramp) {
    level->timeWarp = warp;
    level->timeWarpDuration = duration;
    level->timeWarpRamp = ramp;
}

void CLevel_SetClock(Level* level, GeneralClock* clock) {
    __builtin_delete(level->clock);
    level->clock = clock;
}

// CLevel::AddExpensiveTask
void AddExpensiveTask__6CLevelFP11CSimpleTaskiP6CActor(Level* level, SimpleTask* task, int ownsTask, CActor* owner) {
    push_back__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FRCQ26CLevel9CTaskInfo(&level->expensiveTasks, ExpensiveTask(task, ownsTask, owner));
}

// HandleEndOfVideoStream
void HandleEndOfVideoStream__FPv(void* owner) {
    Level* level = (Level*)owner;
    if (level && level == LevelThatLastInstalledHandlerForEndOfVideoStream)
        level->HandleEndOfVideoStream();
}

// CLevel::SetHandlerForEndOfVideoStream
void SetHandlerForEndOfVideoStream__6CLevelFv(Level* level) {
    if (g_pStreamingVideoManager) {
        LevelThatLastInstalledHandlerForEndOfVideoStream = level;
        g_pStreamingVideoManager->Notify(level, HandleEndOfVideoStream__FPv);
    }
}

// CLevel::SetCurrentFragmentNumber
void SetCurrentFragmentNumber__6CLevelFi(Level* level, int number) {
    level->fragmentNumber = number;
    level->fragment = number ? level->fragments->Get(number) : 0;
}

int AddFragment__6CLevelFP6CActorPCcPCci(Level* level, CActor* actor, const char* nickName, const char* name, int active) {
    int number = FindNumberByNickName__15CLevelFragmentsCFPCc(level->fragments, nickName);
    if (number == 0) {
        number = level->fragments->Size() + 1;
        Fragment* fragment = Add__15CLevelFragmentsFi(level->fragments, number);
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
void SetFingeredActor__6CLevelFiP6CActor(Level* level, int finger, CActor* actor) { level->fingered[finger].link(actor); }

// CLevel::SetFocus of the first focus
void SetFocus__6CLevelFP6CActori(Level* level, CActor* actor, int notify) {
    ActorPtr& focus = level->focus[0];
    ActorPtr& previous = level->previousFocus[0];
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
