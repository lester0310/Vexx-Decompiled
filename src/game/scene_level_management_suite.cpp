// Vexx (GJXP51) - Level.cpp, front part: CLevel
// Range: 0x80046F80 - 0x80050620 (38560 bytes, 66 functions). Functions marked "not written yet" are empty stubs.
// Names without a symbol come from the PS2 match list or are inferred.
#include "game/level_tail_types.hpp"

struct Deity : CActor {
    int word612;
    LevelSettings settings;         // 616
};
struct Matrix4;
struct Region;
struct Collision;

// The parts of the histories that the level needs (history_types.hpp has them all).
struct HistoryValue { int value, limit; };
struct History {
    Vector<HistoryValue> values;
    int table;
    short id;                       // 20
    String file;                    // 24
};
class CHistories {
public:
    Vector<History*> histories;
};
struct HistoryEvent {
    unsigned int id;
    int value;
    int initial;
    HistoryEvent(unsigned int newId, int newValue, int isInitial) {
        id = newId;
        value = newValue;
        initial = isInitial;
    }
};

struct ActorInfo {
    char pad0[20];
    const char* values;             // 20
    const char* typeName;           // 24
    char pad28[248];
    int geometry;                   // 276
};

struct VideoPlayerBase {
    char pad0[8];
    void (*finished)(void*);        // 8
    void* owner;                    // 12
    char pad16[284];
};
struct VideoPlayer : VideoPlayerBase {
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void Render();
    void Notify(void* target, void (*callback)(void*)) {
        finished = callback;
        owner = target;
    }
};

inline bool operator==(const Vector3& a, const Vector3& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float SquaredLength(const Vector3& v) { return v.x * v.x + v.y * v.y + v.z * v.z; }

extern "C" {
extern Vector3 XAxis, YAxis, ZAxis;
extern Vector3 lbl_80303A28;                // 0, 0, 0
extern Vector3 m_ZeroVector__6CActor;
extern int lbl_80303A34;                    // the length of the string below
extern const char* lbl_802A4A64;
extern QuickVector<CActor*> lbl_80303A38;   // the actors that update in this frame
extern QuickVector<CActor*> lbl_80303A44;
extern CActor* lbl_80303A50[3000];
extern CActor* lbl_80306930[1000];
extern int lbl_802A4A68;                    // set while the actors update
extern Level* lbl_802A4A60;                 // the level that waits for the end of a video
extern VideoPlayer* lbl_802A4B48;
extern char lbl_80309C00;                   // the debug object
extern MaterialManager* _g_pMaterialManager;
extern FogManager* _g_pFogManager;
extern void (*lbl_802A6758)();              // waits for the asynchronous loads

int abs(int);
int x_strlen__FPCc(const char*);
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
String* __ct__Q25x_std6stringFPCc(String*, const char*);
void NormalizePath__5CGameFRQ25x_std6string(String*);
char* GetDataFileName__5CGameCFPCcPc(Game*, const char*, char*);
char* DataFileName__5CGameCFPCc(Game*, const char*);
ActorInfo* FindType__14CActorTypeListCFPCc(ActorTypeList*, const char*);
ActorInfo* AddTypeInfoFromFile__14CActorTypeListFPCc(ActorTypeList*, const char*);
void AddReference__14CActorTypeInfoCFPC6CLevel(ActorInfo*, const Level*);
void SetupActor__14CActorTypeInfoCFP6CActor(ActorInfo*, CActor*);
CActor* CreateActor__6CLevelCFPCcPCcPCc(const Level*, const char* type, const char* name, const char* values);
void fn_800BD7D8(CActor*);

void fn_0x80224618(Vector<CActor*>*, int);
void fn_80224BCC(Vector<CActor*>*, unsigned int);                       // reserve
void fn_80225038(Vector<CActor*>*, unsigned int, CActor* const&);       // resize
void fn_8022599C(Vector<CActor*>*);                                     // clear
void fn_80225EB8(Vector<CActor*>*, CActor**);                           // erase
void fn_80225FB4(Vector<CActor*>*, CActor**, CActor* const&);           // insert
void push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(Vector<CActor*>*, CActor* const&);
void swapActors(Vector<CActor*>&, Vector<CActor*>&);
const unsigned int& fn_80225DFC(const unsigned int&, const unsigned int&);      // max
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
void fn_80226014(float* first, float* last, const float& value);        // fill
void popActorMaker(Vector<ActorMaker>*);
void eraseCamera(Vector<Camera*>*, Camera**);
void eraseMicrophone(Vector<Microphone*>*, Microphone**);
CActor** findActor(CActor** first, CActor** last, CActor* const&);
Camera** findCamera(Camera** first, Camera** last, CActor* const&);
Microphone** findMicrophone(Microphone** first, Microphone** last, CActor* const&);
void fn_8022609C(Vector<ExpensiveTask>*, ExpensiveTask*);               // erase

void AddActorNames__10CActorTreeFP6CActor(ActorTree*, CActor*);
void RemoveActorNames__10CActorTreeFP6CActor(ActorTree*, CActor*);
void RemoveActor__10CActorTreeFP6CActor(ActorTree*, CActor*);
void DetachChild__6CActorFP6CActor(CActor*, CActor*);
void RemoveLight__13CLightManagerFP6CLight(void*, CActor*);
int fn_800D24B4(const CActor*);             // the number of the player's controller
void fn_800D6F80(CActor*);
void fn_800C00D4(CActor*, float seconds);   // CActor::UpdateDelay

int fn_8007A564(PerformanceGroups*, const char*);   // CPerformanceGroups::FindFileName
int fn_8007A248(PerformanceGroups*, int, Level*);   // CPerformanceGroups::Play
void fn_8007A0B4(PerformanceGroups*, const char*);
void fn_80042FBC(Game*, int);
Level* fn_80043970(Game*, int id);          // CGame::FindLevel
void CGame_MoveLevelToStandby(Game*, Level*);
void fn_80080BC0(Sounds*, int);             // CSounds::SuppressSound
void CSounds_UnSuppressSound(Sounds*);
void Apply__4CFogCFv(const Fog*);
void SetNonCollidingFaceFlags__15CollisionOctreeUc(unsigned char);
void fn_800D8B98(ActorGrid*, Level*, const char* name, float, float);
void fn_800D8E60(ActorGrid*, QuickVector<CActor*>*, const Vector3&);
void fn_80052C50(FragmentList*);
void CParticleContainer_Update(Particles*);
void CParticleContainer_Render(Particles*, int);
void fn_8008646C(int, int, float, float);   // CInputManager::RumblePlay
void fn_800E7994(Portals*, Camera*);
void fn_800E7A5C(Portals*, Camera*);
void fn_800E7B0C(Portals*, Camera*);
void fn_800E7B10(Portals*, Camera*);
void fn_80084650(void*, Level*);

void fn_800B2DA0(GeneralClock*, int minutes);       // CGeneralClock::AddMinutes
int fn_800B2C2C(GeneralClock*, float seconds);      // CGeneralClock::AddSeconds
void fn_800B2FBC(GeneralClock*, float seconds);     // CGeneralClock::SetSeconds

// Level.cpp, back part
int FollowBehavior__13CJinxedCameraCFv(const Level*);   // CLevel::Flags
int fn_80050A00(const Level*);              // CLevel::CameraCount
Camera* Camera__6CLevelCFi(const Level*, int);
void CLevel_AddCamera(Level*, Camera*);
int MicrophoneCount__6CLevelCFv(const Level*);
void RemoveChildren__6CLevelFP6CActor(Level*, CActor*);
CActor* SpawnActor__6CLevelFP6CActorP6CActor(Level*, CActor*, CActor* parent);
void CLevel_UpdateIncrementalLoad(Level*);
void fn_80050F94(Level*, CActor*);          // CLevel::DoNotUpdateActor
void fn_80050FE4(Level*, float);            // CLevel::UpdateSounds
void fn_80051024(Level*, float);            // CLevel::UpdateNavigationData
void fn_80051078(Level*, float);            // CLevel::UpdateFog
void fn_8005109C(Level*, float);            // CLevel::UpdatePerformanceGroups
void fn_800510C0(Level*, float);            // CLevel::UpdateClock
void fn_80051134(Level*);                   // CLevel::CleanUp
void CLevel_BeginDeferredRender(Level*);
void fn_8005149C(Level*);                   // CLevel::EndDeferredRender
void fn_800514E0(Level*);                   // CLevel::TurnOnFog
void fn_80051524(Level*);                   // CLevel::TurnOffFog
void fn_80051568(Level*, Camera*);          // CLevel::RenderFogPostEffect
void fn_800515D8(Level*, Camera*);          // CLevel::RenderDebugInfo
void fn_800515DC(Level*, Camera*);          // CLevel::RenderPortals
void fn_8005163C(Level*, Camera*);          // CLevel::RenderParticlesIfAppropriate
void CLevel_SetupPostRenderSpecialEffects(Level*, Camera*);
void CLevel_FinishPostRenderSpecialEffects(Level*);
void CLevel_FinishPostRenderSpecialEffectsAfterOverlays(Level*);
void fn_800517F8(Level*, Camera*);          // CLevel::EndRender
void fn_80051D20(Level*, short link, CActor* sender, const void* data);     // CLevel::TriggerLinks
int PlayerCount__6CLevelCFv(const Level*);
CActor* Player__6CLevelCFi(const Level*, int);
void SetDeity__6CLevelFP6CDeity(Level*, Deity*);
void CLevel_SetRendered(Level*, int);
void CLevel_SetWasJustMovedOffStandby(Level*, int);
void CGame_StartThreadedLevelLoad(Level*, float);   // the symbol has another name; it loads the next part of the level

// This part
void AddChildren__6CLevelFP6CActor(Level*, CActor*);
int FindUpdateReferencePoint(const Level*, Vector3&);
void fn_80048A94(Level*);
void fn_8004A2E8(Level*);
int fn_8004A5D4(const Level*, Vector3&);
void fn_8004A870(const Level*, QuickVector<CActor*>&);
void fn_8004AAF8(Level*, const float* times);
void fn_8004AC54(Level*, const float* times);
void fn_8004AEA4(Level*, const float* times, const QuickVector<CActor*>& actors);
void fn_8004B290(Level*, const float* times);
void fn_8004B92C(Level*, Camera*);
void CLevel_RenderAlphaTriangles(Level*);
void fn_8004C7D0(Level*, Camera*);
void fn_8004F3FC(Level*, const void* event);
void fn_8004F490(Level*);
void fn_8004F94C(Level*, const ClockTime*);
void fn_8004FA04(Level*, float);
Camera* fn_8004FB04(Level*);
void AddMenuMicrophone__6CLevelFv(Level*);
}

template <class T> inline bool Exists(T* pointer) {
    bool exists = true;
    if (!pointer)
        exists = false;
    return exists;
}
// The bodies of two functions of the back part, which retail expands here.
inline void SpawnNow(Level* level, CActor* actor, CActor* parent) {
    if (actor) {
        AddActor__6CLevelFP6CActorP6CActor(level, actor, parent);
        actor->Initialize();
        if (!actor->Has(1024))
            actor->Start();
    }
}
inline void SendToAll(Level* level, int event, const void* sender, const void* data) {
    for (DeepIterator it(level->actors->First()); it.HasMore(); ++it)
        it.actor->HandleEvent(event, sender, data);
}
inline bool IsUpdating(const CActor* actor) { return !fn_800D2358(actor, 16384) && actor->active; }

inline bool IsFinished(int orphan, const SimpleTask* task) { return orphan || task->done; }

inline void RemoveFrom(Vector<CActor*>& actors, CActor* const& actor) {
    CActor** found = findActor(actors.first, actors.last, actor);
    if (found != actors.last)
        fn_80225EB8(&actors, found);
}

// Keeps the list in the order of updateOrder.
inline void InsertByOrder(Vector<CActor*>& actors, CActor* actor) {
    if (actor->active) {
        int inserted = 0;
        for (CActor** it = actors.first; !inserted && it != actors.last; ++it) {
            if ((*it)->updateOrder > actor->updateOrder) {
                inserted = 1;
                fn_80225FB4(&actors, it, actor);
            }
        }
        if (!inserted)
            push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&actors, actor);
    }
}

inline void Append(Vector<CActor*>& actors, CActor* actor) {
    push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&actors, actor);
}

inline void AddUpdating(Vector<CActor*>& actors, CActor* actor) {
    actor->SetUpdateIndex(actors.Size());
    Append(actors, actor);
}

inline void UpdateActor(Level* level, CActor* actor, float seconds) {
    if (actor->level == level) {
        int index = actor->updateIndex;
        int starts = actor->Has(0x200000) && !index;
        if (index) {
            actor->SetUpdateIndex(0);
            level->updatedActors[index] = 0;
        }
        Vector3 before = actor->position;
        actor->motion = actor->attachment ? actor->attachment->motion : m_ZeroVector__6CActor;
        actor->Update(seconds);
        actor->lastPosition = before;
        if (starts)
            actor->SetUpdating(1);
        if (actor->Has(0x200000))
            AddUpdating(level->updatingActors, actor);
    }
}

inline void UpdateSortedActors(Level* level, Vector<CActor*>& actors, const float* times) {
    if (!actors.IsEmpty()) {
        for (CActor** it = actors.first; it != actors.last; ++it) {
            CActor* actor = *it;
            if (actor->DelayTime() > 0.0f)
                fn_800C00D4(actor, times[actor->timeKind]);
            else if (IsUpdating(actor))
                UpdateActor(level, actor, times[actor->timeKind]);
        }
        fn_8022599C(&actors);
    }
}

inline Camera* CameraAt(const Vector<Camera*>& cameras, int index) {
    return index >= 0 && index < cameras.Size() ? cameras[index] : 0;
}

inline bool HasCamera(const Level* level) {
    bool has = true;
    if (!(fn_80050A00(level) > 0))
        has = false;
    return has;
}

inline void SetActorId(Level* level, CActor* actor) {
    unsigned int id = actor->id;
    if (id) {
        Vector<CActor*>& actors = level->actorsById;
        if (id >= actors.Reserved())
            fn_80224BCC(&actors, fn_80225DFC(id + 1, 1000));
        if (id >= actors.Count())
            fn_80225038(&actors, id + 1, 0);
        actors[id] = actor;
    }
}

struct CameraReverseIterator {
    Camera** position;
    CameraReverseIterator() : position(0) {}
    Camera* operator*() const { return *(position - 1); }
    CameraReverseIterator& operator++() {
        --position;
        return *this;
    }
    bool operator!=(Camera** other) const {
        bool different = true;
        if (position == other)
            different = false;
        return different;
    }
};

extern "C" {
// CLevel::DoSetup
void fn_8004878C(Level* level) {
    if (level->deity)
        level->settings = level->deity->settings;
    level->Setup();
}

// CLevel::Setup
void fn_800488C0(Level* level) {
    fn_8007A0B4(level->performances, level->settings.unknown44.data);
    Apply__4CFogCFv(&level->settings.fog);
    fn_80048A94(level);
    if (Exists(level->navigation))
        level->navigation->V2(level);
    fn_8004F94C(level, 0);
    fn_8004F490(level);
    if (FollowBehavior__13CJinxedCameraCFv(level) & 2) {
        if (!Camera__6CLevelCFi(level, 0))
            CLevel_AddCamera(level, fn_8004FB04(level));
        if (!MicrophoneCount__6CLevelCFv(level))
            AddMenuMicrophone__6CLevelFv(level);
    }
    if (FollowBehavior__13CJinxedCameraCFv(level) & 1)
        fn_80042FBC(_g_Game, level->word44);
}

// CLevel::SetupWorldCollisionOctree
void fn_800489C0(Level* level) {
    if (level->collision) {
        CollisionFile* file;
        while (!(file = level->collision->file))
            lbl_802A6758();
        CollisionNode* node = file->nodes[0];
        if (node && node->kind == 4)
            level->limits = node->octree;
        fn_800D8B98(level->collisionGrid, level, "Collision grids", 7.0f, 2.0f);
    } else {
        level->limits = 0;
        fn_800D8B98(level->collisionGrid, 0, "Collision grids", 7.0f, 2.0f);
    }
}

void AddChildren__6CLevelFP6CActor(Level* level, CActor* parent) {
    for (CActor* child = parent->FirstChild(); child; child = child->next) {
        child->level = level;
        AddActorNames__10CActorTreeFP6CActor(level->actors, child);
        SetActorId(level, child);
        AddChildren__6CLevelFP6CActor(level, child);
    }
}

void RemoveActor__6CLevelFP6CActor(Level* level, CActor* actor) {
    actor->HandleRemoval();
    if (actor->id)
        level->actorsById[actor->id] = 0;
    RemoveChildren__6CLevelFP6CActor(level, actor);
    RemoveActorNames__10CActorTreeFP6CActor(level->actors, actor);
    if (actor->parent)
        DetachChild__6CActorFP6CActor(actor->parent, actor);
    if (!actor->word124)
        RemoveActor__10CActorTreeFP6CActor(level->actors, actor);
    actor->level = 0;
    if (actor->IsDamagedBy(8))
        RemoveFrom(level->players, actor);
    if (actor->IsDamagedBy(4096)) {
        Vector<Camera*>& cameras = level->cameras;
        Camera** found = findCamera(cameras.first, cameras.last, actor);
        if (found != cameras.last)
            eraseCamera(&cameras, found);
    }
    if (actor->IsDamagedBy(2048)) {
        Vector<Microphone*>& microphones = level->microphones;
        Microphone** found = findMicrophone(microphones.first, microphones.last, actor);
        if (found != microphones.last)
            eraseMicrophone(&microphones, found);
    }
    if (actor == level->deity)
        SetDeity__6CLevelFP6CDeity(level, 0);
    if (actor->IsDamagedBy(8192))
        RemoveLight__13CLightManagerFP6CLight(level->lights, actor);
    if (actor->updateIndex) {
        int index = actor->updateIndex;
        actor->SetUpdateIndex(0);
        level->updatedActors.first[index] = 0;
    }
    if (actor->renderIndex) {
        int index = actor->renderIndex;
        actor->SetRenderIndex(0);
        level->renderedActors.first[index] = 0;
    }
    RemoveFrom(level->timedActors, actor);
    RemoveFrom(level->earlyActors, actor);
    RemoveFrom(level->lateActors, actor);
}

CActor* CreateActor__6CLevelCFPCcPCc(const Level* level, const char* type, const char* fileName) {
    char path[260];
    CActor* actor = 0;
    GetDataFileName__5CGameCFPCcPc(_g_Game, fileName, path);
    ActorInfo* info = FindType__14CActorTypeListCFPCc(_g_Game->actorTypes, path);
    if (!info)
        info = AddTypeInfoFromFile__14CActorTypeListFPCc(_g_Game->actorTypes, path);
    if (!info) {
        actor = CreateActor__6CLevelCFPCcPCcPCc(level, type, path, 0);
    } else if (info->geometry) {
        actor = 0;
    } else if (info) {
        AddReference__14CActorTypeInfoCFPC6CLevel(info, level);
        actor = CreateActor__6CLevelCFPCcPCcPCc(level, type, info->typeName, info->values);
        if (actor)
            SetupActor__14CActorTypeInfoCFP6CActor(info, actor);
    }
    if (actor)
        fn_800BD7D8(actor);
    return actor;
}

// CLevel::DoCleanUpAndInitialUpdateManagement
void fn_8004A2E8(Level* level) {
    fn_80051134(level);
    fn_80052C50(level->fragments);
    if (level->movedOffStandby) {
        CLevel_SetWasJustMovedOffStandby(level, 0);
        int reason = 256;
        fn_80051D20(level, 28, 0, &reason);
    }
    while (level->actors->count == 0 && !level->actorMakers.IsEmpty()) {
        ActorMaker make = level->actorMakers.Back();
        popActorMaker(&level->actorMakers);
        SpawnNow(level, make(), 0);
    }
}

// CLevel::Update
void fn_8004A414(Level* level, float seconds) {
    level->word432 = 1.0f;
    SetNonCollidingFaceFlags__15CollisionOctreeUc(0);
    if (level->pendingStandby && !level->isStandby) {
        CLevel_SetRendered(level, 0);
        level->SetStandby(1);
    }
    level->updateTime = 0.0f;
    if (level->loadState != 0 && level->loadState != 11) {
        CGame_StartThreadedLevelLoad(level, seconds);
        return;
    }
    float timeKinds[3];
    float* times = timeKinds;
    fn_8004A2E8(level);
    float realSeconds = seconds;
    float levelSeconds = realSeconds;
    if (level->timeWarp != 0.0f) {
        levelSeconds = realSeconds * level->timeWarpRamp;
        if (level->timeWarp > 0.0f)
            level->timeWarp = max__H1Zf_5x_stdRCX01T1_RCX01(level->timeWarp - realSeconds, 0.0f);
        times[0] = levelSeconds;
        times[1] = realSeconds * level->timeWarpDuration;
        times[2] = realSeconds;
    } else {
        fn_80226014(times, times + 3, realSeconds);
    }
    level->updateTime = levelSeconds;
    level->totalTime += levelSeconds;
    fn_800510C0(level, levelSeconds);
    fn_8004AAF8(level, times);
    fn_8005109C(level, levelSeconds);
    fn_8004FA04(level, levelSeconds);
    CParticleContainer_Update(level->particles);
    fn_80051024(level, seconds);
    fn_80051078(level, seconds);
    fn_80050FE4(level, seconds);
    CLevel_UpdateIncrementalLoad(level);
    ++level->updateCount;
}

// CLevel::FindUpdateReferencePoint
int fn_8004A5D4(const Level* level, Vector3& point) {
    int found = 0;
    point.Set(0.0f, 0.0f, 0.0f);
    for (int i = 0; !found && i < level->cameras.Size(); ++i) {
        Camera* camera = CameraAt(level->cameras, i);
        if (camera->active) {
            point = camera->position;
            found = 1;
        }
    }
    if (!found) {
        CActor* player = Player__6CLevelCFi(level, 0);
        if (player) {
            point = player->position;
            found = 1;
        }
    }
    return found;
}

// CLevel::FindRenderReferencePoint
int fn_8004A6F0(const Level* level, Vector3& point, const Camera* camera) {
    int found = 0;
    point.Set(0.0f, 0.0f, 0.0f);
    if (camera) {
        point = camera->position;
        found = 1;
    }
    for (int i = 0; !found && i < level->cameras.Size(); ++i) {
        Camera* other = CameraAt(level->cameras, i);
        if (other->active) {
            point = other->position;
            found = 1;
        }
    }
    if (!found) {
        CActor* player = Player__6CLevelCFi(level, 0);
        if (player) {
            point = player->position;
            found = 1;
        }
        if (!found && level->settings.flags)
            LogWarning__5CGameFPCce(_g_Game, "Could not find camera or player for using render distances.");
    }
    return found;
}

// CLevel::ListAllUpdatingActors
void fn_8004A870(const Level* level, QuickVector<CActor*>& actors) {
    for (DeepIteratorAll it(level->actors->First()); it.HasMore(); ++it) {
        CActor* actor = *it;
        if (IsUpdating(actor) || actor->DelayTime() > 0.0f) {
            if (actors.last < actors.limit)
                actors.Add(actor);
            else
                LogWarning__5CGameFPCce(_g_Game, "Too many updating actors - limit is %i", actors.Capacity());
        }
    }
}

// CLevel::ListAllRenderingActors
void fn_8004A99C(const Level* level, QuickVector<CActor*>& normal, QuickVector<CActor*>& special) {
    for (DeepIteratorAll it(level->actors->First()); it.HasMore(); ++it) {
        CActor* actor = *it;
        if (actor->IsRendering()) {
            int order = actor->order;
            if (order == 0) {
                if (normal.last < normal.limit)
                    normal.Add(actor);
                else
                    LogWarning__5CGameFPCce(_g_Game, "Too many normal rendering actors - limit is %i", normal.Capacity());
            } else if (order < 112 || order > 118) {
                if (special.last < special.limit)
                    special.Add(actor);
                else
                    LogWarning__5CGameFPCce(_g_Game, "Too many special rendering actors - limit is %i", special.Capacity());
            }
        }
    }
}

// CLevel::ListUpdatingActors by the PS2 list; it also updates them
void fn_8004AAF8(Level* level, const float* times) {
    lbl_80303A38.Clear();
    lbl_802A4A68 = 1;
    Vector3 point;
    if (Exists(level->updateGrid) && level->updateGrid->cells.Size() > 0 && fn_8004A5D4(level, point))
        fn_800D8E60(level->updateGrid, &lbl_80303A38, point);
    else if (!level->settings.flags)
        fn_8004A870(level, lbl_80303A38);
    const QuickVector<CActor*>& actors = lbl_80303A38;
    fn_8022599C(&level->updatingActors);
    push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&level->updatingActors, 0);
    fn_8004B290(level, times);
    fn_8004AEA4(level, times, actors);
    fn_8004AC54(level, times);
    lbl_802A4A68 = 0;
    CActor** end = level->updatedActors.End();
    for (CActor** it = level->updatedActors.Begin(); it != end; ++it) {
        if (*it)
            fn_80050F94(level, *it);
    }
    swapActors(level->updatingActors, level->updatedActors);
}

// CLevel::UpdateLastActors
void fn_8004AC54(Level* level, const float* times) { UpdateSortedActors(level, level->lateActors, times); }

// CLevel::UpdateRegularActors
void fn_8004AEA4(Level* level, const float* times, const QuickVector<CActor*>& actors) {
    CActor** end = actors.last;
    for (CActor** it = actors.first; it != end; ++it) {
        CActor* actor = *it;
        if (actor->DelayTime() > 0.0f) {
            fn_800C00D4(actor, times[actor->timeKind]);
        } else if (actor->active) {
            int order = actor->updateOrder;
            if (order != 0) {
                if (order < 0)
                    InsertByOrder(level->earlyActors, actor);
                else
                    InsertByOrder(level->lateActors, actor);
            } else {
                if (IsUpdating(actor))
                    UpdateActor(level, actor, times[actor->timeKind]);
                if (actor->updateOrder < 0)
                    InsertByOrder(level->earlyActors, actor);
            }
        }
    }
}

// CLevel::UpdateFirstActors
void fn_8004B290(Level* level, const float* times) { UpdateSortedActors(level, level->earlyActors, times); }

void CLevel_Render(Level* level) {
    level->currentCamera = 0;
    if (lbl_802A4B48)
        lbl_802A4B48->Render();
    if (level->loadState == 0 || level->loadState == 11) {
        if (HasCamera(level)) {
            Vector<Camera*>& cameras = level->cameras;
            if (!(FollowBehavior__13CJinxedCameraCFv(level) & 2))
                CLevel_SetupPostRenderSpecialEffects(level, cameras[0]);
            CameraReverseIterator it;
            for (it.position = cameras.last; it != cameras.first; ++it) {
                Camera* camera = *it;
                if (camera->active) {
                    level->currentCamera = camera;
                    fn_8004C7D0(level, camera);
                    level->RenderView(camera);
                    fn_800517F8(level, camera);
                    level->currentCamera = 0;
                }
            }
            if (!(FollowBehavior__13CJinxedCameraCFv(level) & 2)) {
                fn_8004C7D0(level, cameras[0]);
                CLevel_FinishPostRenderSpecialEffects(level);
                fn_800517F8(level, cameras[0]);
            }
            for (it.position = cameras.last; it != cameras.first; ++it) {
                Camera* camera = *it;
                if (camera->active) {
                    level->currentCamera = camera;
                    fn_8004C7D0(level, camera);
                    level->RenderOverlays(camera);
                    fn_800517F8(level, camera);
                    level->currentCamera = 0;
                }
            }
            for (it.position = cameras.last; it != cameras.first; ++it) {
                Camera* camera = *it;
                if (camera->active) {
                    level->currentCamera = camera;
                    fn_8004C7D0(level, camera);
                    CParticleContainer_Render(level->particles, 2);
                    fn_800517F8(level, camera);
                    level->currentCamera = 0;
                }
            }
            if (!(FollowBehavior__13CJinxedCameraCFv(level) & 2)) {
                fn_8004C7D0(level, cameras[0]);
                CLevel_FinishPostRenderSpecialEffectsAfterOverlays(level);
                fn_800517F8(level, cameras[0]);
            }
        } else {
            fn_8004C7D0(level, 0);
            level->RenderView(0);
            level->RenderOverlays(0);
            fn_800517F8(level, 0);
        }
    }
    level->currentCamera = 0;
}

// CLevel::Render through one camera
void fn_8004B7E8(Level* level, Camera* camera) {
    _g_pMaterialManager->level = level;
    Camera* previous = level->currentCamera;
    if (camera)
        level->currentCamera = camera;
    level->renderCamera = camera;
    if (level->loadState == 0 || level->loadState == 11) {
        const Fog& fog = level->settings.fog;
        fn_800E7994(level->portals, camera);
        _g_pMaterialManager->level = level;
        fn_80084650(level->word472, level);
        Apply__4CFogCFv(&fog);
        fn_800E7A5C(level->portals, camera);
        fn_800514E0(level);
        CLevel_BeginDeferredRender(level);
        fn_8004B92C(level, camera);
        fn_8005149C(level);
        fn_800515DC(level, camera);
        Apply__4CFogCFv(&fog);
        _g_pFogManager->TurnOn();
        CLevel_RenderAlphaTriangles(level);
        fn_8005163C(level, camera);
        fn_80051524(level);
        fn_800515D8(level, camera);
        fn_800E7B0C(level->portals, camera);
        fn_80051568(level, camera);
        fn_800E7B10(level->portals, camera);
    }
    level->currentCamera = previous;
    level->renderCamera = 0;
}

// CLevel::ActivateRumble: the strength falls with the distance from a point, down to `falloff` at the radius
void fn_8004F234(Level* level, float strength, float duration, float radius, float falloff, const Vector3& position) {
    float scaled = strength;
    float squaredRadius = radius * radius;
    for (int i = 0; i < PlayerCount__6CLevelCFv(level); ++i) {
        CActor* player = Player__6CLevelCFi(level, i);
        if (fn_800D24B4(player) <= 7) {
            int isNear = 0;
            if (squaredRadius == 0.0f) {
                isNear = 1;
            } else {
                Vector3 toPlayer = position - player->position;
                float squared = SquaredLength(toPlayer);
                if (squared <= squaredRadius) {
                    isNear = 1;
                    if (falloff == 1.0f) {
                        scaled = strength;
                    } else {
                        scaled = (1.0f - falloff) * ((squaredRadius - squared) / squaredRadius) + falloff;
                        if (scaled == 0.0f)
                            isNear = 0;
                    }
                }
            }
            if (isNear && !_g_Game->clock->IsStopped(fn_800D24B4(player)))
                fn_8008646C(fn_800D24B4(player), 0, _g_Game->clock->scale * _g_Game->clock->seconds * scaled, duration);
        }
    }
}

// CLevel::TriggerHistoryEvents
void fn_8004F3FC(Level* level, const void* event) { SendToAll(level, 7, 0, event); }

// CLevel::TriggerAllHistoryEvents
void fn_8004F490(Level* level) {
    if (Exists(_g_Game->histories)) {
        int count = _g_Game->histories->histories.Size();
        for (int i = 0; i < count; ++i) {
            short history = i + 1;
            String name;
            __ct__Q25x_std6stringFPCc(&name, _g_Game->histories->histories[i]->file.data);
            int items = _g_Game->histories->histories[i]->values.Size();
            for (int j = 0; j < items; ++j) {
                HistoryEvent event((history << 16) | (unsigned short)(j + 1), _g_Game->histories->histories[i]->values[j].value, 1);
                fn_8004F3FC(level, &event);
            }
        }
    }
}

// CLevel::PlayPerformanceGroup
void fn_8004F5E0(Level* level, const char* fileName) {
    PerformanceGroups* performances = level->performances;
    String path;
    __ct__Q25x_std6stringFPCc(&path, DataFileName__5CGameCFPCc(_g_Game, fileName));
    NormalizePath__5CGameFRQ25x_std6string(&path);
    int index = fn_8007A564(performances, path.data);
    if (index < 0)
        LogWarning__5CGameFPCce(_g_Game, "Performance group not found: '%s'", fileName);
    else if (fn_8007A248(performances, index, level))
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Playing group '%s'\n", fileName);
    else
        LogWarning__5CGameFPCce(_g_Game, "Could not play group: '%s'", fileName);
}

// CLevel::SetClockFractionOfDay: moves the clock the short way round, one minute at a time, so that all clock events happen
void fn_8004F6CC(Level* level, float fraction) {
    while (fraction < 0.0f)
        fraction += 1.0f;
    GeneralClock* clock = level->clock;
    while (fraction > 1.0f)
        fraction -= 1.0f;
    int secondsPerDay = clock->SecondsPerDay();
    int half = secondsPerDay / 2;
    int now = clock->Now();
    float exact = fraction * secondsPerDay;
    int target = (int)exact;
    float rest = exact - target;
    if (target != now) {
        int seconds = now - target;
        int backwards = seconds < 0;
        seconds = abs(seconds);
        if (seconds > half) {
            seconds = secondsPerDay - seconds;
            backwards = !backwards;
        }
        int minutes = seconds / clock->secondsPerMinute;
        seconds %= clock->secondsPerMinute;
        for (; minutes; --minutes) {
            ClockTime before = clock->time;
            fn_800B2DA0(clock, backwards ? -1 : 1);
            fn_8004F94C(level, &before);
        }
        if (seconds > 0) {
            float step = seconds;
            ClockTime before = clock->time;
            if (backwards)
                step = -step;
            if (fn_800B2C2C(clock, step) > 1)
                fn_8004F94C(level, &before);
        }
    }
    fn_800B2FBC(clock, (float)(int)clock->time.seconds + rest);
}

// CLevel::TriggerClockEvents
void fn_8004F94C(Level* level, const ClockTime* before) {
    Vector<CActor*>& actors = level->timedActors;
    for (unsigned int i = 0; i < actors.Count(); ++i) {
        CActor* actor = actors[i];
        actor->HandleEvent(3, 0, before);
        actor->HandleEvent(4, 0, before);
    }
}

// CLevel::UpdateExpensiveTasks
void fn_8004FA04(Level* level, float) {
    if (!level->expensiveTasks.IsEmpty()) {
        ExpensiveTask& entry = level->expensiveTasks.Front();
        int orphan = 0;
        SimpleTask* task = entry.task;
        if (entry.hasOwner && !entry.owner.target)
            orphan = 1;
        else if (!task->done)
            task->Run();
        if (IsFinished(orphan, task)) {
            ExpensiveTask& first = level->expensiveTasks.Front();
            if (first.ownsTask) {
                delete first.task;
                first.task = 0;
            }
            fn_8022609C(&level->expensiveTasks, level->expensiveTasks.Begin());
        }
    }
}

// CLevel::HandleEndOfVideoStream
void fn_800501B4(Level* level) {
    lbl_802A4A60 = 0;
    if (lbl_802A4B48)
        lbl_802A4B48->Notify(0, 0);
    SendToAll(level, 46, 0, 0);
}

// CLevel::SetStandby, also for the levels that belong to it
void fn_80050268(Level* level, int standby) {
    if (!level->isStandby && standby) {
        Game* game = _g_Game;
        if (level->settings.flags & 512) {
            CGame_MoveLevelToStandby(game, level);
        } else {
            level->isStandby = 1;
            int reason = 2048;
            SendToAll(level, 28, 0, &reason);
            Vector<int>& children = level->standbyChildren;
            for (int* it = children.first; it != children.last; ++it) {
                Level* child = fn_80043970(game, *it);
                if (child)
                    fn_80050268(child, 1);
            }
        }
    }
}

// CLevel::SuppressSounds
void fn_80050388(Level* level, int suppress) {
    if (suppress) {
        fn_80080BC0(level->sounds, 1);
        for (DeepIterator it(level->actors->First()); it.HasMore(); ++it) {
            if (it.actor->sounds)
                fn_80080BC0(it.actor->sounds, 1);
        }
    } else {
        CSounds_UnSuppressSound(level->sounds);
        for (DeepIterator it(level->actors->First()); it.HasMore(); ++it) {
            if (it.actor->sounds)
                CSounds_UnSuppressSound(it.actor->sounds);
        }
    }
}

// CLevel::StopSounds
void fn_80050484(Level* level) {
    if (Exists(level->sounds))
        fn_80080DC0(level->sounds);
    for (DeepIterator it(level->actors->First()); it.HasMore(); ++it) {
        CActor* actor = it.actor;
        Sounds* sounds = actor->sounds;
        if (sounds) {
            fn_80080DC0(sounds);
            fn_800D6F80(actor);
        }
    }
}
}
