// Vexx (GJXP51) - Level.cpp, back part: the small CLevel functions that retail emits after the static initializer
// Range: 0x80050620 - 0x80052340 (7456 bytes, 95 functions)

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
};

// A list in a buffer of its caller.
template <class T> struct QuickVector {
    T* first;
    T* last;
    T* limit;
    QuickVector(T* buffer, int count) : first(buffer), last(buffer), limit(buffer + count) {}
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

struct ExpensiveTask {
    SimpleTask* task;
    safe_ptr<CActor> owner;
    int priority;
    int hasOwner;
    ExpensiveTask(SimpleTask* newTask, int newPriority, CActor* newOwner) : task(newTask) {
        owner.link(newOwner);
        priority = newPriority;
        hasOwner = newOwner != 0;
    }
};

struct String {
    const char* data;
    inline ~String();
};

struct DebugWatch { char pad0[40]; int renderProps; };

extern "C" {
extern Vector3 XAxis, YAxis, ZAxis;
extern const float lbl_8025A494;            // 0.0f
extern char lbl_80309C16;                   // the CDebug object
extern const char lbl_8025A210[];
extern const Property lbl_8025A37C;
extern const char lbl_8025A38C[], lbl_8025A3AC[];
extern DebugWatch lbl_8030A8BC;
extern MaterialManager* _g_pMaterialManager;
extern FogManager* _g_pFogManager;
extern PostProcessing* _s_pPostProcessing__15CPostProcessing;
extern void* lbl_8030A0B4;                  // the profiler
extern Level* lbl_802A4A60;                 // the level that waits for the end of a video
extern VideoPlayer* lbl_802A4B48;
extern const char* m_EmptyData__Q25x_std6string;

void fn_0x80224618(Vector<CActor*>*, int);
void fn_0x8022473C(Vector<int>*, int);
Sounds* fn_80080D24(void*);
void fn_80080D74(Sounds*, int);
int fn_80047188(Level*);
ActorType* FindType__14CActorTypeListCFPCc(ActorTypeList*, const char*);
int AddActorInstances__6CLevelFPCcPC6CActor(Level*, const char*, const CActor*);
void CParticleContainer_EnableParticleSystem(Particles*);
void fn_80053408(Particles*);               // CParticleContainer::InitializeParticleSystem
void fn_800EC3FC(PropTree*, Level*);
void CProp_SetRenderPlacement(Prop*, Level*);
void CProp_RemoveRenderPlacement(Prop*, Level*);
void popProp(Vector<Prop*>*);
void fn_802229B8(Vector<Level*>*, Level* const&);
Camera** fn_8022617C(Camera**, Camera**, Camera* const&);
void fn_802261B0(Vector<Camera*>*, Camera* const&);
void eraseCamera(Vector<Camera*>*, Camera**);
void fn_802258DC(Vector<Camera*>*);
Microphone** fn_80225C54(Microphone**, Microphone**, Microphone* const&);
void fn_80225C88(Vector<Microphone*>*, Microphone* const&);
void eraseMicrophone(Vector<Microphone*>*, Microphone**);
void fn_8022593C(Vector<Microphone*>*);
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
void fn_8022599C(Vector<CActor*>*);         // clear
void fn_8007F9A8(Sounds*, Level*);          // CSounds::Update
void fn_80125E54(void*);
void fn_8007A690(PerformanceGroups*, float);    // CPerformanceGroups::Update
int fn_800B30A8(GeneralClock*, float);      // CGeneralClock::Update
void fn_8004F94C(Level*, const ClockTime*); // CLevel::TriggerClockEvents
void fn_800EC928(PropTree*);
void CMaterialManager_DeferredPreRender(MaterialManager*);
int FollowBehavior__13CJinxedCameraCFv(const Level*);   // CLevel::Flags, the same code
void fn_800F3DD0(void*);
void fn_800F3E14(void*);
void fn_800E7AA4(Portals*, Camera*);        // CPortalManager::Render
void CParticleContainer_Render(Particles*, int);
void fn_8007B78C(PostEffects*);             // CPostEffects::TurnOnAllEffects
void fn_8007B7EC(PostEffects*);             // CPostEffects::TurnOffAllEffects
void fn_8007BA64(PostProcessing*);          // CPostProcessing::StartRender
void fn_8007C0B0(PostProcessing*);          // CPostProcessing::StopRender
void fn_8007C15C(PostProcessing*);          // CPostProcessing::StopRenderAfterOverlays
void fn_8007C208(PostProcessing*);          // CPostProcessing::Display
void fn_8007C270(PostProcessing*);          // CPostProcessing::DisplayAfterOverlays
void fn_8007C2D8(PostProcessing*);          // CPostProcessing::Clear
void fn_800DDB60(Camera*, Matrix4*);
int fn_8004D850(const Level*, QuickVector<Region*>&, const Vector3&, const void*, const CActor*);   // CLevel::FindRegions
Region* fn_800EB638(const QuickVector<Region*>&);   // CRegion::FirstFluidRegion
void __11CDamageInfofiP6CActorP9CParticle(DamageInfo*, float, int, const CActor*, void*);
CActor* fn_800ED340(void*, float, unsigned int, unsigned int, float, float, float, float, float, float);
CActor* fn_800ECDD8(void*, float, float, float, float, float, float, float, float, const Camera*);
void fn_8004F234(Level*, float, float, float, float, const Vector3&);   // CLevel::ActivateRumble
void fn_8008646C(int, int, float);          // CInputManager::RumblePlay
int GetProperty__15CTextFileParserFPvPC9CProperty(TextFileParser*, void*, const Property*);
String* __ct__Q25x_std6stringFPCc(String*, const char*);
void __as__Q25x_std6stringFPCc(void*, const char*);
void NormalizePath__5CGameFRQ25x_std6string(String*);
void Delete__Q25x_std6stringFv(String*);
int fn_8007A564(PerformanceGroups*, const char*);   // CPerformanceGroups::FindFileName
void fn_8007A600(PerformanceGroups*, int);          // CPerformanceGroups::StopPlaying
void fn_80226220(void*, const ExpensiveTask&);
int FindNumberByNickName__15CLevelFragmentsCFPCc(FragmentList*, const char*);
Fragment* Add__15CLevelFragmentsFi(FragmentList*, int);
CActor* __ct__6CActorFv_800BA1C4(void*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
void SetActor__14CLevelFragmentFP6CActor(Fragment*, CActor*);
void SetUpdated__14CLevelFragmentFi(Fragment*, int);
void SetRendered__14CLevelFragmentFi(Fragment*, int);
CActor* __rf__17safe_ptrCFv(const ActorPtr*);
}
inline String::~String() {
    if (data != m_EmptyData__Q25x_std6string)
        Delete__Q25x_std6stringFv(this);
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
    if (fn_8004D850(level, regions, position, 0, 0) > 0)
        region = fn_800EB638(regions);
    return region;
}
template <class T> inline bool Exists(T* pointer) {
    bool exists = true;
    if (!pointer)
        exists = false;
    return exists;
}

extern "C" {
void fn_80050620() {}

// CLevel::Flags; retail shares the symbol with a camera getter that has the same code
int FollowBehavior__13CJinxedCameraCFv(const Level* level) { return level->flags; }

void fn_8005062C() {}

Vector3* XAxis__6CLevelFv() { return &XAxis; }
Vector3* YAxis__6CLevelFv() { return &YAxis; }
Vector3* ZAxis__6CLevelFv() { return &ZAxis; }

void fn_80050654(Level* level) {
    fn_0x80224618(&level->endingActors, 15);
    fn_0x8022473C(&level->standbyChildren, 10);
    level->particlesInitialized = 0;
    level->noParticles = 0;
    level->particlesEnabled = 0;
    Sounds* sounds = fn_80080D24(__nw__19CGameClassAllocatorUi(24));
    if (level->sounds)
        fn_80080D74(level->sounds, 3);
    level->sounds = sounds;
    fn_80047188(level);
}

void AddActorInstancesFromType__6CLevelFPCcPC6CActor(Level* level, const char* typeName, const CActor* parent) {
    ActorType* type = FindType__14CActorTypeListCFPCc(_g_Game->actorTypes, typeName);
    if (type) {
        Vector<const char**>& files = type->files;
        for (int i = 0; i < files.Size(); ++i) {
            AddActorInstances__6CLevelFPCcPC6CActor(level, *files.first[i], parent);
            if (level->loadState == 10)
                break;
        }
    }
}

// CLevel::EnableParticleSystem
void fn_80050780(Level* level) {
    if (!level->noParticles && !level->particlesEnabled) {
        CParticleContainer_EnableParticleSystem(level->particles);
        level->particlesEnabled = 1;
    }
}

// CLevel::InitializeParticleSystem
void fn_800507D0(Level* level) {
    if (!level->noParticles && !level->particlesInitialized) {
        fn_80053408(level->particles);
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
void fn_800508B0(Level* level) {
    Vector<Prop*>& props = level->props;
    while (props.last > props.first) {
        Prop* prop = *(props.last - 1);
        popProp(&props);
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
void fn_80050998(Level* level, const char* fileName) {
    Level* child = _g_Game->CreateLevel(0);
    Load__6CLevelFPCc(child, fileName);
    fn_802229B8(&level->childLevels, child);
}

// CLevel::CameraCount
int fn_80050A00(const Level* level) { return level->cameras.Size(); }

Camera* Camera__6CLevelCFi(const Level* level, int index) {
    if (index >= 0 && index < level->cameras.Size())
        return level->cameras.first[index];
    return 0;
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
    fn_802258DC(&level->cameras);
    AddOneCamera(level, camera);
}

int MicrophoneCount__6CLevelCFv(const Level* level) { return level->microphones.Size(); }

Microphone* Microphone__6CLevelCFi(const Level* level, int index) {
    if (index >= 0 && index < level->microphones.Size())
        return level->microphones.first[index];
    return 0;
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
void fn_80050C3C(Level* level, Microphone* microphone) {
    fn_8022593C(&level->microphones);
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
        SpawnActor__6CLevelFP6CActorP6CActor(level, actor, parent);
    }
}

CActor* SpawnActor__6CLevelFP6CActorP6CActor(Level* level, CActor* actor, CActor* parent) {
    SpawnNow(level, actor, parent);
    return actor;
}

Prop* CreateProp__6CLevelCFPCc(const Level* level, const char* fileName) {
    char path[256];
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
void fn_80050F80(Level* level) { level->updateTime = lbl_8025A494; }

void CLevel_UpdateIncrementalLoad() {}

// CLevel::DoNotUpdateActor
void fn_80050F94(Level* level, CActor* actor) {
    if (actor->level == level) {
        actor->updateIndex = 0;
        actor->SetUpdating(0);
    }
}

// CLevel::UpdateSounds
void fn_80050FE4(Level* level) {
    if (Exists(level->sounds))
        fn_8007F9A8(level->sounds, level);
}

// CLevel::UpdateNavigationData
void fn_80051024(Level* level) {
    if (Exists(level->navigation))
        level->navigation->Update(level);
}

// CLevel::UpdateFog
void fn_80051078(Level* level) { fn_80125E54(level->visibility); }

// CLevel::UpdatePerformanceGroups
void fn_8005109C(Level* level, float seconds) { fn_8007A690(level->performances, seconds); }

// CLevel::UpdateClock
void fn_800510C0(Level* level, float seconds) {
    ClockTime before = level->clock->time;
    if (fn_800B30A8(level->clock, seconds * level->clockRate) > 1)
        fn_8004F94C(level, &before);
}

// CLevel::CleanUp
void fn_80051134(Level* level) {
    for (unsigned int i = 0; i < level->endingActors.Count(); ++i) {
        CActor* actor = level->endingActors.first[i];
        RemoveActor__6CLevelFP6CActor(level, actor);
        delete actor;
    }
    fn_8022599C(&level->endingActors);
    fn_8022599C(&level->actors280);
}

// CLevel::RenderProps
int fn_800511E8(Level* level, Camera* camera) {
    int rendered = 0;
    if (level->props.last > level->props.first && camera && lbl_8030A8BC.renderProps) {
        rendered = 1;
        fn_800EC928(level->propTree);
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
    while (it != end && (*it)->order < 0) {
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
        pending = 0;
    }
}

void fn_8005149C() { _g_pMaterialManager->DeferredRender(1, 1); }

// CLevel::TurnOnFog
void fn_800514E0() {
    if (_g_pFogManager)
        _g_pFogManager->TurnOn();
}

// CLevel::TurnOffFog
void fn_80051524() {
    if (_g_pFogManager)
        _g_pFogManager->TurnOff();
}

// CLevel::RenderFogPostEffect
void fn_80051568(Level* level, Camera* camera) {
    if (camera && camera->portalPass)
        return;
    if (_g_pFogManager && !(FollowBehavior__13CJinxedCameraCFv(level) & 2))
        _g_pFogManager->RenderPostEffect();
}

// CLevel::RenderDebugInfo
void fn_800515D8() {}

// CLevel::RenderPortals
void fn_800515DC(Level* level, Camera* camera) {
    if (camera) {
        if (lbl_8030A0B4)
            fn_800F3DD0(lbl_8030A0B4);
        fn_800E7AA4(level->portals, camera);
        if (lbl_8030A0B4)
            fn_800F3E14(lbl_8030A0B4);
    }
}

// CLevel::RenderParticlesIfAppropriate
void fn_8005163C(Level* level, Camera* camera) {
    int pass = 0;
    if (camera)
        pass = camera->portalPass;
    if (pass == 0 || pass == 3) {
        CMaterialManager_DeferredPreRender(_g_pMaterialManager);
        CParticleContainer_Render(level->particles, 1);
        _g_pMaterialManager->DeferredRender(1, 1);
    }
}

void CLevel_SetupPostRenderSpecialEffects(Level* level, Camera* camera) {
    fn_8007B78C(level->postEffects);
    _s_pPostProcessing__15CPostProcessing->camera = camera;
    _s_pPostProcessing__15CPostProcessing->level = level;
    fn_8007BA64(_s_pPostProcessing__15CPostProcessing);
    fn_8007C2D8(_s_pPostProcessing__15CPostProcessing);
}

void CLevel_FinishPostRenderSpecialEffects() {
    fn_8007C0B0(_s_pPostProcessing__15CPostProcessing);
    _s_pPostProcessing__15CPostProcessing->level = 0;
    _s_pPostProcessing__15CPostProcessing->camera = 0;
    fn_8007C208(_s_pPostProcessing__15CPostProcessing);
}

void CLevel_FinishPostRenderSpecialEffectsAfterOverlays(Level* level) {
    fn_8007C15C(_s_pPostProcessing__15CPostProcessing);
    _s_pPostProcessing__15CPostProcessing->level = 0;
    _s_pPostProcessing__15CPostProcessing->camera = 0;
    fn_8007C270(_s_pPostProcessing__15CPostProcessing);
    fn_8007B7EC(level->postEffects);
}

int CLevel_GetCurrentCameraMatrix(const Level* level, Matrix4* matrix) {
    Camera* camera = level->currentCamera;
    int found = Exists(camera);
    if (found)
        fn_800DDB60(camera, matrix);
    return found;
}

// CLevel::EndRender
void fn_800517F8(Level*, Camera* camera) {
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
int fn_8005191C(Level* level, const CActor* attacker, const float& amount, const int& kinds, int damageOthers,
                int damageAttacker, int damageKind, const CActor* except) {
    int damaged = 0;
    for (DeepIteratorAll it(level->actors->First()); it.HasMore(); ++it) {
        CActor* actor = it.actor;
        if (actor != except && actor->IsAlive() && (actor != attacker ? damageOthers : damageAttacker) &&
            (kinds == 0 || actor->IsDamagedBy(kinds))) {
            damaged = 1;
            DamageInfo damage;
            __11CDamageInfofiP6CActorP9CParticle(&damage, amount, damageKind, attacker, 0);
            actor->TakeDamage(damage, 1);
        }
    }
    return damaged;
}

// CLevel::ActivateScreenShake
void fn_80051A44(Level* level, float seconds, unsigned int kind, unsigned int axes, float limitX, float limitY, float speedX,
                 const Vector3& position, float speedY, float nearScale, float farScale) {
    CActor* shake = fn_800ED340(__nw__FUi(696), seconds, kind, axes, limitX, limitY, speedX, speedY, nearScale, farScale);
    SetPosition__6CActorFRC7vector3(shake, position);
    SpawnNow(level, shake, 0);
}

// CLevel::ActivateScreenFlash
CActor* fn_80051B6C(Level* level, float a, float b, float c, float d, float e, float f, float g, float h,
                    const Vector3& position, const Camera* camera) {
    CActor* flash = fn_800ECDD8(__nw__FUi(672), a, b, c, d, e, f, g, h, camera);
    SetPosition__6CActorFRC7vector3(flash, position);
    SpawnNow(level, flash, 0);
    return flash;
}

// CLevel::ActivateRumble at an actor
void fn_80051CA0(Level* level, CActor* actor, float a, float b, float c, float d) {
    fn_8004F234(level, a, b, c, d, actor->position);
}

void fn_80051CC4(Level*, int player, float strength) {
    GameClock* clock = _g_Game->clock;
    if (!(clock->stopped & (1 << player)))
        fn_8008646C(player, 0, clock->scale * clock->seconds * strength);
}

// CLevel::TriggerLinks
void fn_80051D20(Level* level, short link, CActor* sender, const void* data) {
    for (DeepIterator it(level->actors->First()); it.HasMore(); ++it)
        it.actor->HandleEvent(link, sender, data);
}

int PlayerCount__6CLevelCFv(const Level* level) { return level->players.Size(); }

CActor* Player__6CLevelCFi(const Level* level, int index) {
    CActor* player = 0;
    if (index >= 0 && index < level->players.Size())
        player = level->players.first[index];
    return player;
}

// CLevel::ParseProperty
int fn_80051E0C(Level* level, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, level, &lbl_8025A37C))
        parsed = 1;
    return parsed;
}

void SetDeity__6CLevelFP6CDeity(Level* level, Deity* deity) {
    if (deity && level->deity)
        LogWarning__5CGameFPCce(_g_Game, lbl_8025A38C);
    level->deity = deity;
}

// CLevel::StopPerformanceGroup
void fn_80051EB4(Level* level, const char* fileName) {
    PerformanceGroups* performances = level->performances;
    String path;
    __ct__Q25x_std6stringFPCc(&path, DataFileName__5CGameCFPCc(_g_Game, fileName));
    NormalizePath__5CGameFRQ25x_std6string(&path);
    int index = fn_8007A564(performances, path.data);
    if (index < 0)
        LogWarning__5CGameFPCce(_g_Game, lbl_8025A3AC, fileName);
    else
        fn_8007A600(performances, index);
}

// CLevel::IsEmpty
bool fn_80051F54(const Level* level) {
    return level->actors->count == 0 && level->children.last <= level->children.first;
}

// CLevel::ActivateTimeWarp
void fn_80051F88(Level* level, float warp, float duration, float ramp) {
    level->timeWarp = warp;
    level->timeWarpDuration = duration;
    level->timeWarpRamp = ramp;
}

void CLevel_SetClock(Level* level, GeneralClock* clock) {
    __builtin_delete(level->clock);
    level->clock = clock;
}

// CLevel::AddExpensiveTask
void fn_80051FD0(Level* level, SimpleTask* task, int priority, CActor* owner) {
    fn_80226220(level->expensiveTasks, ExpensiveTask(task, priority, owner));
}

// HandleEndOfVideoStream
void fn_80052054(void* owner) {
    Level* level = (Level*)owner;
    if (level && level == lbl_802A4A60)
        level->HandleEndOfVideoStream();
}

// CLevel::SetHandlerForEndOfVideoStream
void fn_800520A0(Level* level) {
    if (lbl_802A4B48) {
        lbl_802A4A60 = level;
        lbl_802A4B48->Notify(level, fn_80052054);
    }
}

// CLevel::SetCurrentFragmentNumber
void fn_800520CC(Level* level, int number) {
    level->fragmentNumber = number;
    CActor* fragment = 0;
    if (number)
        fragment = number > level->fragments->Size() ? 0 : level->fragments->first[number - 1];
    level->fragment = fragment;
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
void fn_80052204(Level* level, int finger, CActor* actor) { level->fingered[finger].link(actor); }

// CLevel::SetFocus of the first focus
void fn_80052234(Level* level, CActor* actor, int notify) {
    ActorPtr& focus = level->focus[0];
    ActorPtr& previous = level->previousFocus[0];
    previous = focus;
    focus.link(actor);
    if (notify) {
        if (previous.Exists()) {
            int gained = 0;
            __rf__17safe_ptrCFv(&previous)->HandleEvent(25, 0, &gained);
        }
        if (focus.Exists() && actor == focus) {
            int gained = 1;
            __rf__17safe_ptrCFv(&focus)->HandleEvent(25, 0, &gained);
        }
    }
}
}
