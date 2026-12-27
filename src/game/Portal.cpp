// Portal.cpp, 0x800E25E4 - 0x800E80A4.
// INFERRED: the file name, from the class.
#pragma implementation "portal.hpp"
#include "game/portal_types.hpp"

struct CGame;
struct CActorTree;
struct CPlane { int word0; float x, y, z, distance; int word20, word24, word28, word32; };
struct CSceneNode { char pad0[8]; void* planes; };              // INFERRED
struct CSceneOwnerBase { char pad0[72]; };
struct CSceneOwner : CSceneOwnerBase {                          // INFERRED
    virtual void V1(); virtual void V2(); virtual void V3();
    virtual const CSceneNode* Find(int key);                    // 4
};
struct CSceneRendererBase { char pad0[88]; };
struct CSceneRenderer : CSceneRendererBase {                    // INFERRED
    VIRTUALS8(A)
    virtual void EnablePlane(int, int);                         // 9
    virtual void DisablePlane(int, int);                        // 10
};
struct CSceneTree { int word0; CSceneRenderer* renderer; int word8; int key; CSceneOwner* owner; };  // INFERRED
// The geometry of the actor that shows the level
static inline CSceneTree* SceneTreeOf(const CActor* scene) { return reinterpret_cast<CSceneTree*>(scene->m_geometry); }

struct CLevelCreationInfo {
    String fileName;
    int word4, word8, word12, word16, word20, word24, word28, word32, word36;
    String string40;
    CLevelCreationInfo();
};
struct CMaterialManagerBase { char pad0[12620]; };
struct CMaterialManager : CMaterialManagerBase {
    VIRTUALS8(A)
    virtual void V9(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void DeferredRender(int, int);                      // 13
};

extern "C" {
extern CGame* _g_Game;
extern CMaterialManager* _g_pMaterialManager;
extern CActor::dynamic_cast_info_type m_dynamic_cast_info__6CActor;
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
unsigned char m_WorldDepth__14CPortalManager __attribute__((aligned(8))) = 0;                              // the number of portals that the view went through
int lbl_802A630C = 1;

}
CActor::dynamic_cast_info_type CPortal::m_dynamic_cast_info = {&m_dynamic_cast_info__6CActor};
extern "C" {
void* __nw__FUi(unsigned int);
CPortalManagerHelper* __ct__23CPS2PortalManagerHelperFP14CPortalManagerP6CLevel(void*, CPortalManager*, CLevel*);     // constructor of the GameCube helper
void __builtin_delete(void*);
int x_printf__FPCce(const char*, ...);
float x_ModAngle2__Ff(float);
void* x_memset__FPvii(void*, int, int);

void ChangeToDataFileName__5CGameCFRQ25x_std6string(CGame*, String&);
void CMaterialManager_DeferredPreRender(CMaterialManager*);

// x_std::vector<safe_ptr<CActor> >
void pop_back__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___Fv(Vector<ActorPtr>*);                            // pop_back
ActorPtr* actorVectorErase(Vector<ActorPtr>*, ActorPtr*);       // erase
ActorPtr* find_P17safe_ptr_6CActor__P6CActor___5x_stdFP17safe_ptr_6CActor_P17safe_ptr_6CActor_RCP6CActor(ActorPtr*, ActorPtr*, CActor* const&);    // find
CActor* __rf__17safe_ptrCFv(const ActorPtr*);

// CActorInfoList<CActor, CPortal::CNearbyActorInfo>
void clear__Q25x_std156list_Q25x_std54pair_17safe_ptr_6CActor__Q27CPortal16CNearbyActorInfo__Q25x_std75allocator_Q25x_std54pair_17safe_ptr_6CActor__Q27CPortal16CNearbyActorInfo___Fv(CNearbyActors*);                               // clear
void Erase__52CActorInfoList_6CActor_Q27CPortal16CNearbyActorInfo_FPC6CActor(CNearbyActors*, CActor*);                      // INFERRED: Erase
void infoListReduce(CNearbyActors*);                            // Reduce

// x_std::vector<CPortal*>
void erase__Q25x_std48vector_P7CPortal_Q25x_std20allocator_P7CPortal__FPP7CPortal(Vector<CPortal*>*, CPortal**);                 // erase
CPortal** portalFind(CPortal**, CPortal**, CPortal* const&);    // find
void portalPushBack(Vector<CPortal*>*, CPortal* const&);        // push_back


void UpdateAutomaticPortal__7CPortalFf(CPortal*, float);
void Initialize__7CPortalFv(CPortal*);
void BuildThroughMatrices__7CPortalFv(CPortal*);
void UpdateNearbyActors__7CPortalFf(CPortal*, float);
void CalculateRotationThroughPortal__7CPortalFv(CPortal*);
void RenderCrossPortalActors__14CPortalManagerFv(CPortalManager*);
void setupManager(CPortalManager*);
void ClearCrossPortalActors__14CPortalManagerFv(CPortalManager*);
int Add__20CPortalManagerHelperFP7CPortal(CPortalManagerHelper*, CPortal*);
int Remove__20CPortalManagerHelperFP7CPortal(CPortalManagerHelper*, CPortal*);
}

extern "C" {
CLevel* FindLevelByFileName__5CGameCFPCc(CGame*, const char*);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
struct CActorByName { CActor* actor; void Next() { actor = actor->m_nextOfSameName; } };
CActorByName FirstActorByName__10CActorTreeCFPCc(CActorTree*, const char*, ...);
void ForceMaterial__9CGeometryFi(void* geometry, int);
void RemoveEffect__15CPostProcessingFPQ215CPostProcessing7CEffect(void* postProcessing, CSnapshotEffect*);       // INFERRED: takes the effect off the list
extern void* _s_pPostProcessing__15CPostProcessing;
void unrefTexture(CSnapshotTexture*);
void RemoveCrossPortalActor__14CPortalManagerFP6CActor(CPortalManager*, CActor*);
void AddCrossPortalActor__14CPortalManagerFP6CActor(CPortalManager*, CActor*);
void RemoveActorToMonitor__7CPortalFP6CActor(CPortal*, CActor*);
void AddActorToMonitor__7CPortalFP6CActorf(CPortal*, CActor*, float);
void CLevel_SetPendingReload(CLevel*, int);
void PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo(CGame*, const CLevelCreationInfo&);
int IsLevelPushScheduled__5CGameFv(CGame*);                                        // INFERRED: the number of levels that still have to load
CNearbyActorInfo* Add__52CActorInfoList_6CActor_Q27CPortal16CNearbyActorInfo_FP6CActor(CNearbyActors*, CActor*);         // INFERRED: Add
CActor* infoListActor(const CNearbyActorList::iterator&);
CNearbyActorInfo* infoListInfo(const CNearbyActorList::iterator&);
void MoveActorThroughPortal__7CPortalFP6CActor(CPortal*, CActor*);
int InterLevelPortal__7CPortalCFv(const CPortal*);
void TriggerLinks__6CLevelFsP6CActorPCv(CLevel*, int cause, CActor*, const int& flags);   // INFERRED: triggers the causes of a kind
void x_sincos__FfRfRf(float, float&, float&);
matrix4 __ml__FRC7matrix4RC7matrix4(const matrix4&, const matrix4&);           // the product
void ReceiveActor__7CPortalFP6CActorRC7CPortal(CPortal*, CActor*, const CPortal&);
void TriggerCausesDueToActorCrossing__7CPortalFP6CActor(CPortal*, CActor*);
const CPlane* GetPlaneByName__16CSplittingPlanesCFPCc(void*, const char* name);
}

inline void PushTargetLevel(const String& fileName) {
    CGame* game = _g_Game;
    CLevelCreationInfo info;
    info.word8 = 0;
    info.word4 = 0;
    info.word20 = 1;
    info.word24 = 1;
    info.fileName = fileName;
    PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo(game, info);
}

// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80268D64[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80268D90[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80268DAC[] = "Filename not saved in release builds.";
extern const char lbl_80268DD4[] = "";

inline float Abs(float value) { return value < 0.0f ? -value : value; }
inline bool IsWithin(float value, float limit) { return Abs(value) <= limit; }
inline bool IsNearPortalPlane(float distance) {
    const float limit = 0.5f;
    return Abs(distance) <= limit;
}

inline void operator*=(matrix4& matrix, const matrix4& other) { matrix = __ml__FRC7matrix4RC7matrix4(matrix, other); }
inline void RotateY(matrix4& matrix, float angle) {
    if (angle != 0.0f) {
        float sine, cosine;
        x_sincos__FfRfRf(angle, sine, cosine);
        matrix4 rotation;
        rotation.M[0][1] = rotation.M[0][3] = rotation.M[1][0] = rotation.M[1][2] = rotation.M[1][3] = rotation.M[2][1] = rotation.M[2][3] = rotation.M[3][0] = rotation.M[3][1] = rotation.M[3][2] = 0.0f;
        rotation.M[1][1] = rotation.M[3][3] = 1.0f;
        rotation.M[0][0] = cosine;
        rotation.M[2][0] = sine;
        rotation.M[0][2] = -sine;
        rotation.M[2][2] = cosine;
        matrix = __ml__FRC7matrix4RC7matrix4(rotation, matrix);
    }
}
// Gauss-Jordan elimination with row pivots, as in fn_8018d5ec.
inline bool Invert(matrix4& matrix) {
    float work_space[4][8];
    float a;
    int j, jr, k, pivot;
    int i, row[4];

    for (j = 0; j < 4; j++) {
        float* w = work_space[j];
        const float* m = matrix.M[j];
        w[0] = m[0];
        w[1] = m[1];
        w[2] = m[2];
        w[3] = m[3];
        w[4] = 0.0f;
        w[5] = 0.0f;
        w[6] = 0.0f;
        w[7] = 0.0f;
        w[4 + j] = 1.0f;
        row[j] = j;
    }

    for (i = 0; i < 4; i++) {
        k = i;
        a = Abs(work_space[row[k]][k]);
        for (j = i + 1; j < 4; j++) {
            jr = row[j];
            if (a < Abs(work_space[jr][i])) {
                k = j;
                a = Abs(work_space[jr][i]);
            }
        }

        pivot = row[k];
        row[k] = row[i];
        row[i] = pivot;

        a = work_space[pivot][i];
        if (a == 0.0f)
            return false;

        work_space[pivot][i] = 1.0f;
        switch (i + 1) {
        case 1: work_space[pivot][1] /= a;
        case 2: work_space[pivot][2] /= a;
        case 3: work_space[pivot][3] /= a;
        case 4: work_space[pivot][4] /= a;
        case 5: work_space[pivot][5] /= a;
        case 6: work_space[pivot][6] /= a;
        case 7: work_space[pivot][7] /= a;
        }

        for (j = i + 1; j < 4; j++) {
            jr = row[j];
            a = -work_space[jr][i];
            if (a == 0.0f)
                continue;
            work_space[jr][i] = 0.0f;
            switch (i + 1) {
            case 1: work_space[jr][1] += (a * work_space[pivot][1]);
            case 2: work_space[jr][2] += (a * work_space[pivot][2]);
            case 3: work_space[jr][3] += (a * work_space[pivot][3]);
            case 4: work_space[jr][4] += (a * work_space[pivot][4]);
            case 5: work_space[jr][5] += (a * work_space[pivot][5]);
            case 6: work_space[jr][6] += (a * work_space[pivot][6]);
            case 7: work_space[jr][7] += (a * work_space[pivot][7]);
            }
        }
    }

    for (i = 3; i > 0; --i) {
        pivot = row[i];
        for (j = i - 1; j >= 0; --j) {
            jr = row[j];
            a = work_space[jr][i];
            switch (i) {
            case 0: work_space[jr][0] -= (a * work_space[pivot][0]);
            case 1: work_space[jr][1] -= (a * work_space[pivot][1]);
            case 2: work_space[jr][2] -= (a * work_space[pivot][2]);
            case 3: work_space[jr][3] -= (a * work_space[pivot][3]);
            case 4: work_space[jr][4] -= (a * work_space[pivot][4]);
            case 5: work_space[jr][5] -= (a * work_space[pivot][5]);
            case 6: work_space[jr][6] -= (a * work_space[pivot][6]);
            case 7: work_space[jr][7] -= (a * work_space[pivot][7]);
            }
        }
    }

    for (j = 0; j < 4; j++) {
        jr = row[j];
        matrix.M[j][0] = work_space[jr][4];
        matrix.M[j][1] = work_space[jr][5];
        matrix.M[j][2] = work_space[jr][6];
        matrix.M[j][3] = work_space[jr][7];
    }

    return true;
}

inline bool InRange(float value, float low, float high) {
    bool in = false;
    if (value >= low && value <= high)
        in = true;
    return in;
}

CPortal::~CPortal() {
    if (Snapshot && m_geometry)
        ForceMaterial__9CGeometryFi(m_geometry, -1);
    while (targets.size())
        pop_back__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___Fv(&targets);
    if (snapshot) {
        RemoveEffect__15CPostProcessingFPQ215CPostProcessing7CEffect(_s_pPostProcessing__15CPostProcessing, snapshot);
        delete snapshot;
        snapshot = 0;
    }
    if (snapshotTexture) {
        unrefTexture(snapshotTexture);
        delete snapshotTexture;
        snapshotTexture = 0;
    }
}

extern "C" CActor* FindTargetActor__7CPortalCFv(CPortal* self) {
    CGame* game = _g_Game;
    CActor* found = 0;
    CLevel* level;
    const char* text;  // INFERRED: one variable for the level name and the default actor name; it keeps the two branches below
    if (self->targetLevel.Length()) {
        text = self->targetLevel.data;
        level = FindLevelByFileName__5CGameCFPCc(game, text);
        if (!level)
            LogWarning__5CGameFPCce(game, "Could not find automatic portal target level '%s'", self->targetLevel.data);
    } else {
        level = self->m_level;
    }
    if (level) {
        const char* name;
        if (!self->targetName.Length()) {
            text = self->m_name;
            name = text;
        } else {
            name = self->targetName.data;
        }
        for (CActorByName i = FirstActorByName__10CActorTreeCFPCc(reinterpret_cast<CActorTree*>(level->m_actors), name); !found && i.actor; i.Next()) {
            if (i.actor != self)
                found = i.actor;
        }
        if (!found)
            LogWarning__5CGameFPCce(game, "Could not find automatic portal target actor '%s'", name);
    }
    return found;
}

#pragma interface "portal_inlines"  // only used in place
inline void CPortal::OpenAutomaticPortal(CActor* actor) {
    HandleFingeredActor(actor);
    HandleCause(6, 0, "Opened");
}

#pragma interface "portal_inlines"  // only used in place
inline void CPortal::CloseAutomaticPortal() {
    HandleFingeredActor(this);
    HandleCause(6, 0, "Closed");
}

extern "C" int ActorIsCloseToCrossing__7CPortalCFRC6CActor(const CPortal* self, const CActor* actor, const CActor* camera) {
    int close = 0;
    vector3 unscaled = self->UnscaledLocalPosition(actor->m_position);
    vector3 local = self->LocalPosition(actor->m_position);
    if (IsNearPortalPlane(unscaled.z)) {
        const CBounds* bounds = self->Bounds();
        if (bounds) {
            float x = bounds->m_size.x * 0.5f;
            float y = bounds->m_size.y * 0.5f;
            float left = bounds->m_center.x - x;
            float bottom = bounds->m_center.y - y;
            float right = bounds->m_center.x + x;
            float top = bounds->m_center.y + y;
            if (InRange(local.x, left, right) && InRange(local.y, bottom, top))
                close = 1;
        } else {
            LogWarning__5CGameFPCce(_g_Game, "Portal did not have necessary bounds information.");
        }
    }
    if (close && camera)
        close = self->LocalPosition(camera->m_position).z >= 0.0f;
    return close;
}

// Strings of messages that left no code. The second one is used below.
extern const char lbl_80268E8C[] = "Portal closes while opening";
extern const char lbl_80268EA8[] = "Retrying level load for target portal in level: %s";
extern const char lbl_80268EDC[] = "Portal closes while waiting";

inline bool IsNegative(float value) { return value < 0.0f; }

// The small functions of this file come out late, in the order of the source. These four stand here, as in the PS2 build.
#pragma implementation
#pragma interface

// Name INFERRED (not recovered): describes what the code does.
inline const CActor::dynamic_cast_info_type* CPortal::dynamic_cast_info() const { return &m_dynamic_cast_info; }

inline CPortal::CPortal(const char* type, const char* name, const char* values, CPortalManager* newManager)
    : CActor(type, name, values), Mirror(0), Snapshot(0), float628(90.0f), targets(Allocator()), snapshot(0), snapshotTexture(0), word656(0), manager(newManager) {
    Initialize__7CPortalFv(this);
}

inline void CPortal::Update(float seconds) {
    infoListReduce(&nearbyActors);
    UpdateNearbyActors__7CPortalFf(this, seconds);
    CActor::Update(seconds);
    if (automaticDistance != 0.0f)
        UpdateAutomaticPortal__7CPortalFf(this, seconds);
    SetRendered(0);
}

// The original linker removed the separate copy of ActorIsNear, which nothing calls, but kept its constant 0 (0x8026924C), behind the
// constant of Update. symfix.py removes ours. The game runs the copy that is expanded in UpdateAutomaticPortal.
inline int CPortal::ActorIsNear(const CActor* actor, float factor) const {
    int near = 0;
    if (!HasState(actor, 0x1000000)) {
        if (IsNegative(automaticDistance)) {
            near = m_isOn;
        } else {
            const vector3& there = actor->m_position;
            const vector3& here = m_position;
            float distance = automaticDistance * factor;
            float x = there.x - here.x;
            float square = x * x;
            float range = distance * distance;
            if (square <= range) {
                float z = there.z - here.z;
                if (z * z + square <= range)
                    near = InRange((there.y - here.y) / factor, automaticLow, automaticHigh);
            }
        }
    }
    return near;
}
#pragma interface "portal_inlines"  // only used in place

extern "C" void UpdateAutomaticPortal__7CPortalFf(CPortal* self, float) {
    CGame* game = _g_Game;
    CLevel* level = self->m_level;
    CAutomaticPortalState& state = self->automaticState;
    CActor* player = level->Player(0);
    float factor = state.state == CAutomaticPortalState::kClosed ? 1.0f : 1.1f;
    CActor* camera = level->Camera(0);
    bool near = false;
    if (camera && player && !IsDead(player) && self->ActorIsNear(player, factor))
        near = true;
    state.updates++;
    switch (state.state) {
    case CAutomaticPortalState::kClosed:
        if (self->m_isOn && lbl_802A630C && near) {
            if (!self->targetLevel.Length()) {
                CActor* target = FindTargetActor__7CPortalCFv(self);
                if (target) {
                    state.Set(CAutomaticPortalState::kOpen);
                    self->OpenAutomaticPortal(target);
                }
            } else {
                level->PrepareForLevelLoad(self, self->targetLevel.data);
                PushTargetLevel(self->targetLevel);
                state.Set(CAutomaticPortalState::kLoading);
            }
        }
        break;
    case CAutomaticPortalState::kLoading:
        if (self->m_isOn && near && lbl_802A630C) {
            const String& fileName = self->targetLevel;
            CLevel* targetLevel = FindLevelByFileName__5CGameCFPCc(game, fileName.data);
            if (targetLevel) {
                CActor* target = FindTargetActor__7CPortalCFv(self);
                if (target) {
                    state.Set(CAutomaticPortalState::kOpen);
                    targetLevel->SetUpdated(0);
                    level->SetAllowsOthersToUpdate(0);
                    targetLevel->PrepareForPlayerEntry(1);
                    self->OpenAutomaticPortal(target);
                }
            } else if (state.updates % 5 == 0 && !IsLevelPushScheduled__5CGameFv(game)) {
                LogWarning__5CGameFPCce(_g_Game, lbl_80268EA8, fileName.data);
                PushTargetLevel(fileName);
            }
        } else {
            self->CloseAutomaticPortal();
            state.Set(CAutomaticPortalState::kClosed);
        }
        break;
    case CAutomaticPortalState::kOpen:
        if (self->m_isOn && near && lbl_802A630C) {
            if (self->IsAutomatic() && ActorIsCloseToCrossing__7CPortalCFRC6CActor(self, player, camera)) {
                AddCrossPortalActor__14CPortalManagerFP6CActor(level->m_portalManager, player);
                AddActorToMonitor__7CPortalFP6CActorf(self, player, 0.0f);
                state.Set(CAutomaticPortalState::kCrossing);
            }
        } else {
            self->CloseAutomaticPortal();
            state.Set(CAutomaticPortalState::kClosed);
        }
        break;
    case CAutomaticPortalState::kCrossing:
        if (!self->m_isOn || !near || !lbl_802A630C) {
            if (player) {
                RemoveCrossPortalActor__14CPortalManagerFP6CActor(level->m_portalManager, player);
                player->SetRendered(1);
                RemoveActorToMonitor__7CPortalFP6CActor(self, player);
            }
            self->CloseAutomaticPortal();
            state.Set(CAutomaticPortalState::kClosed);
        } else if (self->IsAutomatic()) {
            if (ActorIsCloseToCrossing__7CPortalCFRC6CActor(self, player, camera)) {
                AddCrossPortalActor__14CPortalManagerFP6CActor(level->m_portalManager, player);
            } else {
                RemoveCrossPortalActor__14CPortalManagerFP6CActor(level->m_portalManager, player);
                player->SetRendered(1);
                RemoveActorToMonitor__7CPortalFP6CActor(self, player);
                state.Set(CAutomaticPortalState::kOpen);
            }
        }
        break;
    case CAutomaticPortalState::kCrossed:
        break;
    case CAutomaticPortalState::kClosing:
        self->CloseAutomaticPortal();
        state.Set(CAutomaticPortalState::kClosed);
        if (self->targetLevel.Length()) {
            level->SetAllowsOthersToUpdate(0);
            level->SetUpdated(0);
        }
        break;
    }
}

extern "C" void DoAutomaticManagementAfterActorMovedThroughPortal__7CPortalFP6CActor(CPortal* self, CActor* actor) {
    CGame* game = _g_Game;
    CLevel* level = self->m_level;
    CAutomaticPortalState& state = self->automaticState;
    switch (state.state) {
    case CAutomaticPortalState::kClosed:
    case CAutomaticPortalState::kLoading:
    case CAutomaticPortalState::kOpen:
        break;
    case CAutomaticPortalState::kCrossing:
        if (IsKind(actor, 8)) {
            state.Set(CAutomaticPortalState::kCrossed);
            RemoveCrossPortalActor__14CPortalManagerFP6CActor(level->m_portalManager, actor);
            actor->SetRendered(1);
            if (self->targetLevel.Length()) {
                level->SetAllowsOthersToUpdate(1);
                CLevel* target = FindLevelByFileName__5CGameCFPCc(game, self->targetLevel.data);
                if (target) {
                    CLevel_SetPendingReload(target, 0);
                    target->SetUpdated(1);
                    target->SetAllowsOthersToUpdate(0);
                }
            }
        }
        break;
    case CAutomaticPortalState::kCrossed:
        if (IsKind(actor, 0x1000)) {
            state.Set(CAutomaticPortalState::kClosing);
            if (self->targetLevel.Length()) {
                CLevel_SetPendingReload(level, 0);
                CLevel* target = FindLevelByFileName__5CGameCFPCc(game, self->targetLevel.data);
                if (target)
                    CLevel_SetPendingReload(target, 1);
            }
            CActor* player = level->Player(0);
            if (player) {
                RemoveCrossPortalActor__14CPortalManagerFP6CActor(level->m_portalManager, player);
                player->SetRendered(1);
            }
            if (self->targetLevel.Length()) {
                CLevel* target = FindLevelByFileName__5CGameCFPCc(game, self->targetLevel.data);
                if (target) {
                    target->SetUpdated(1);
                    CLevel_SetPendingReload(target, 1);
                    CLevelCreationInfo info;
                    info.fileName = level->m_name;
                    info.word8 = 0;
                    info.word4 = 0;
                    info.word24 = 1;
                    PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo(game, info);
                }
            }
        }
        break;
    }
}

extern "C" void Initialize__7CPortalFv(CPortal* self) {
    self->YResolution = self->XResolution = 256;
    self->YFOV = self->XFOV = 60.0f;
    Identity(self->through);
    Identity(self->throughBack);
    self->rotationThroughPortal = 0.0f;
    self->Status = 0;
    self->Mirror = 0;
    self->Snapshot = 0;
    self->XFOV = 0.0f;
    self->YFOV = 0.0f;
    self->XResolution = 0;
    self->YResolution = 0;
    self->automaticDistance = 0.0f;
    self->automaticFlags = 0;
    self->automaticLow = 0.0f;
    self->automaticHigh = 0.0f;
}

void CPortal::Setup() {
    XFOV *= 0.017453292f;
    YFOV *= 0.017453292f;
    CActor::Setup();
    AddPublicSetting(static_cast<CActor::PublicSettingType>(0x80000));
    if (automaticDistance != 0.0f) {
        const CBounds* bounds = Bounds();
        if (bounds) {
            const vector3& size = bounds->m_size;
            const vector3& scale = m_scale;
            automaticLow = scale.y * (bounds->m_center.y - size.y * 0.5f * 1.4f);
            automaticHigh = scale.y * (bounds->m_center.y + size.y * 0.5f * 1.4f);
        } else {
            LogWarning__5CGameFPCce(_g_Game, "Portal did not have necessary bounds information.");
        }
    }
}

// Name INFERRED (not recovered): describes what the code does.
extern "C" void PrePreRender__7CPortalFR7CCameraUc(CPortal* self, CActor* camera, unsigned char pass) {
    const vector3& scale = self->m_scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass <= 1 && (self->targets.size() || self->Mirror) && self->m_isActive) {
        matrix4 matrix = ObjectToWorldOf(camera);
        self->V98(&matrix, pass);
    }
}

extern "C" void PreRender__7CPortalFR7CCameraUc(CPortal* self, CActor* camera, unsigned char pass) {
    const vector3& scale = self->m_scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass <= 1 && (self->targets.size() || self->Mirror) && self->m_isActive) {
        matrix4 matrix = ObjectToWorldOf(camera);
        self->PreProcess(&matrix, pass);
    }
}

void CPortal::Render(CCamera& camera, unsigned char pass) {
    const vector3& scale = m_scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass > 1)
        return;
    ActorPtr* i = targets.begin();
    while (i != targets.end()) {
        if (!i->target)
            i = actorVectorErase(&targets, i);
        else
            i++;
    }
    if ((targets.size() || Mirror || Snapshot == 1) && m_isActive)
        Render(camera);
}

extern "C" void BuildMirrorMatrix__FR7matrix4RC7vector3RC7vector3(matrix4& matrix, const vector3& point, const vector3& normal) {
    float distance = 2.0f * (point.x * normal.x + point.y * normal.y + point.z * normal.z);
    matrix.M[0][0] = 1.0f - 2.0f * normal.x * normal.x;
    matrix.M[1][0] = -2.0f * normal.x * normal.y;
    matrix.M[2][0] = -2.0f * normal.x * normal.z;
    matrix.M[3][0] = distance * normal.x;
    matrix.M[0][1] = -2.0f * normal.y * normal.x;
    matrix.M[1][1] = 1.0f - 2.0f * normal.y * normal.y;
    matrix.M[2][1] = -2.0f * normal.y * normal.z;
    matrix.M[3][1] = distance * normal.y;
    matrix.M[0][2] = -2.0f * normal.z * normal.x;
    matrix.M[1][2] = -2.0f * normal.z * normal.y;
    matrix.M[2][2] = 1.0f - 2.0f * normal.z * normal.z;
    matrix.M[3][2] = distance * normal.z;
    matrix.M[0][3] = 0.0f;
    matrix.M[1][3] = 0.0f;
    matrix.M[2][3] = 0.0f;
    matrix.M[3][3] = 1.0f;
}

inline float Dot(const vector3& a, const vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// INFERRED: the name. The order matters: normal, distance, then the copy of the point.
inline float DistanceToPlane(const CPlane* plane, const vector3& point) {
    vector3 normal;
    normal.x = plane->x;
    normal.y = plane->y;
    normal.z = plane->z;
    float distance = plane->distance;
    vector3 copy(point.x, point.y, point.z);
    return Dot(normal, copy) - distance;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" int ShouldRenderFrom__7CPortalCFRC7CCamera(const CPortal* self, const CActor* camera) {
    if (!self->m_isActive)
        return 0;
    if (!self->Snapshot && !self->Mirror && self->m_level->m_worldActor && self->m_level->m_worldActor->m_geometry) {
        const CSceneTree* tree = SceneTreeOf(self->m_level->m_worldActor);
        void* planes = tree->owner->Find(tree->key)->planes;
        if (planes) {
            vector3 position;
            position = self->m_position;
            vector3 eye = CopyOfPosition(camera);
            const CPlane* plane = GetPlaneByName__16CSplittingPlanesCFPCc(planes, self->m_name);
            if (plane && DistanceToPlane(plane, eye) < 0.0f)
                return 0;
        }
    }
    return 1;
}

#pragma interface "portal_inlines"  // only used in place
inline void CPortal::CalculateRotationThroughPortal() {
    CActor* target = Target();
    rotationThroughPortal = AnglesOf(target).y + 3.1415927f - AnglesOf(this).y;
    rotationThroughPortal = x_ModAngle2__Ff(rotationThroughPortal);
}

inline vector3 operator*(const vector3& v, float f) { return vector3(v.x * f, v.y * f, v.z * f); }
inline vector3 operator-(const vector3& a, const vector3& b) {
    vector3 result;
    result = a;
    result -= b;
    return result;
}
inline float DotProduct(const vector3& a, const vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }


inline void SetRotation(matrix4& matrix, const radian3& angles) {
    float sx, cx, sy, cy, sz, cz;
    x_sincos__FfRfRf(angles.x, sx, cx);
    x_sincos__FfRfRf(angles.y, sy, cy);
    x_sincos__FfRfRf(angles.z, sz, cz);
    float sxsz = sx * sz;
    float sxcz = sx * cz;
    matrix.M[0][0] = cy * cz + sy * sxsz;
    matrix.M[0][1] = cx * sz;
    matrix.M[0][2] = cy * sxsz - sy * cz;
    matrix.M[1][0] = sy * sxcz - sz * cy;
    matrix.M[1][1] = cx * cz;
    matrix.M[1][2] = sy * sz + sxcz * cy;
    matrix.M[2][0] = cx * sy;
    matrix.M[2][1] = -sx;
    matrix.M[2][2] = cx * cy;
    matrix.M[0][3] = matrix.M[1][3] = matrix.M[2][3] = matrix.M[3][0] = matrix.M[3][1] = matrix.M[3][2] = 0.0f;
    matrix.M[3][3] = 1.0f;
}
inline void Rotate(matrix4& matrix, const radian3& angles) {
    matrix4 rotation;
    SetRotation(rotation, angles);
    matrix = __ml__FRC7matrix4RC7matrix4(rotation, matrix);
}
inline void RotateX(matrix4& matrix, float angle) {
    if (angle != 0.0f) {
        float sine, cosine;
        x_sincos__FfRfRf(angle, sine, cosine);
        matrix4 rotation;
        rotation.M[0][1] = rotation.M[0][2] = rotation.M[0][3] = rotation.M[1][0] = rotation.M[1][3] = rotation.M[2][0] = rotation.M[2][3] = rotation.M[3][0] = rotation.M[3][1] = rotation.M[3][2] = 0.0f;
        rotation.M[0][0] = rotation.M[3][3] = 1.0f;
        rotation.M[1][1] = cosine;
        rotation.M[2][1] = -sine;
        rotation.M[1][2] = sine;
        rotation.M[2][2] = cosine;
        matrix = __ml__FRC7matrix4RC7matrix4(rotation, matrix);
    }
}
typedef float ps_pair __attribute__((mode(PS)));
// The product of two matrices, written with paired singles. INFERRED: the names.
static inline const ps_pair* Pairs(const matrix4& m) { return reinterpret_cast<const ps_pair*>(&m); }
struct PsMatrix : matrix4 {
    PsMatrix() {}
    PsMatrix(ps_pair p0, ps_pair p1, ps_pair p2, ps_pair p3, ps_pair p4, ps_pair p5, ps_pair p6, ps_pair p7) {
        ps_pair* ps = reinterpret_cast<ps_pair*>(this);
        ps[0] = p0; ps[1] = p1; ps[2] = p2; ps[3] = p3; ps[4] = p4; ps[5] = p5; ps[6] = p6; ps[7] = p7;
    }
    vector3 Transform(const vector3& p) const {
        return vector3(M[0][0] * p.x + M[1][0] * p.y + M[2][0] * p.z + M[3][0],
                       M[0][1] * p.x + M[1][1] * p.y + M[2][1] * p.z + M[3][1],
                       M[0][2] * p.x + M[1][2] * p.y + M[2][2] * p.z + M[3][2]);
    }
};
static inline PsMatrix Product(const matrix4& ma, const matrix4& mb) {
    const ps_pair* a = Pairs(ma); const ps_pair* b = Pairs(mb);
    return PsMatrix(
        __builtin_ps_madds0(a[4], b[1], __builtin_ps_madds1(a[2], b[0], __builtin_ps_muls0(a[0], b[0]))),
        __builtin_ps_madds0(a[5], b[1], __builtin_ps_madds1(a[3], b[0], __builtin_ps_muls0(a[1], b[0]))),
        __builtin_ps_madds0(a[4], b[3], __builtin_ps_madds1(a[2], b[2], __builtin_ps_muls0(a[0], b[2]))),
        __builtin_ps_madds0(a[5], b[3], __builtin_ps_madds1(a[3], b[2], __builtin_ps_muls0(a[1], b[2]))),
        __builtin_ps_madds0(a[4], b[5], __builtin_ps_madds1(a[2], b[4], __builtin_ps_muls0(a[0], b[4]))),
        __builtin_ps_madds0(a[5], b[5], __builtin_ps_madds1(a[3], b[4], __builtin_ps_muls0(a[1], b[4]))),
        __builtin_ps_madds0(a[4], b[7], __builtin_ps_madds1(a[2], b[6], __builtin_ps_madds0(a[0], b[6], a[6]))),
        __builtin_ps_madds0(a[5], b[7], __builtin_ps_madds1(a[3], b[6], __builtin_ps_madds0(a[1], b[6], a[7]))));
}

struct CFogManagerBase { char pad0[68]; };
struct CFogManager : CFogManagerBase { virtual void V1(); virtual void V2(); virtual void Update(); };  // INFERRED
extern "C" {
extern CFogManager* _g_pFogManager;
int CSnapshotEffect_InTextureRender();
void* GetMaterial__9CGeometryFv(CGeometry*);                                  // CGeometry::GetMaterial
CSnapshotTexture* GetTextureFromMaterial__16CMaterialManagerCFiii(CMaterialManager*, void* material, int, int);     // INFERRED: the texture of a material
void GetPictureSize__15CSnapshotEffectFPiPi(int* width, int* height);
int VRAM_GetRenderTargetBitmapFormat__Fv();
void SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(CSnapshotTexture*, int format, int width, int height);
void VRAM_RegisterRenderTarget__FR8x_bitmapi(CSnapshotTexture*, int);
CSnapshotEffect* Alloc__15CSnapshotEffectFP8x_bitmap(CSnapshotTexture*);                // CSnapshotEffect::Alloc
void ENG_SetFogStateLocked__Fi(int);
void BeginRender__6CLevelFP7CCamera(CLevel*, CCamera*);                            // INFERRED: CLevel::BeginRender
int ENG_GetBackfaceWinding__Fv();
void ENG_SetBackfaceWinding__F16qbackfacewinding(int);
void ENG_SetCullMode__F9qcullmodei(int, int);
}
inline radian3 operator-(const radian3& a, const radian3& b) { radian3 r; r = a; r.x -= b.x; r.y -= b.y; r.z -= b.z; return r; }
inline void Translate(matrix4& m, const vector3& v) { m.M[3][0] += v.x; m.M[3][1] += v.y; m.M[3][2] += v.z; }
inline vector3 Translation(const matrix4& m) { return vector3(m.M[3][0], m.M[3][1], m.M[3][2]); }
inline void PreTranslate(matrix4& m, const vector3& v) {
    m.M[3][0] += m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z;
    m.M[3][1] += m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z;
    m.M[3][2] += m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z;
    m.M[3][3] += m.M[0][3] * v.x + m.M[1][3] * v.y + m.M[2][3] * v.z;
}

// INFERRED: the name. Reference parameters: the address of `portalPosition` is then a value that gcse shares with the first copy in Render.
static inline vector3 Difference(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
// INFERRED: the name. The position is written through a reference; a plain assignment gives other registers.
static inline void CopyPosition(const CActor& a, vector3& to) { to = a.m_position; }
// INFERRED: the name. The pointer is passed by reference: retail does not reuse the address of this first read for the later ones.
static inline vector3 PositionOf(const CActor* const& actor) { return actor->m_position; }
// INFERRED: the name. The pointer is passed by reference, as in PositionOf: only this gives retail's registers for the copy of the mirrored view.
static inline void AssignTo(matrix4* const& to, const matrix4& from) { *to = from; }
// Draws what is seen through the portal: into a texture (Snapshot), as a mirror, or from the target portal.
void CPortal::Render(CCamera& camera) {
    void* targetPlanes = 0;
    CSceneRenderer* targetRenderer = 0;
    CSceneTree* tree = SceneTreeOf(m_level->m_worldActor);
    CSceneRenderer* renderer = tree->renderer;
    void* planes = tree->owner->Find(tree->key)->planes;
    if (targets.size()) {
        CLevel* level = __rf__17safe_ptrCFv(&targets.front())->m_level;
        CActor* scene = level ? level->m_worldActor : 0;
        if (scene) {
            CSceneTree* targetTree = SceneTreeOf(scene);
            targetRenderer = targetTree->renderer;
            targetPlanes = targetTree->owner->Find(targetTree->key)->planes;
        }
    }
    if (!planes && !targetPlanes && !Snapshot) {
        x_printf__FPCce("PORTAL: ********************\n");
        x_printf__FPCce("PORTAL:\n");
        x_printf__FPCce("PORTAL: No Splitting Planes... bye...\n");
        x_printf__FPCce("PORTAL:\n");
        x_printf__FPCce("PORTAL: ********************\n");
        return;
    }
    vector3 portalPosition;
    vector3 savedPosition;
    vector3 position = PositionOf(&camera);
    portalPosition = m_position;
    const CPlane* plane = 0;
    ObjectToWorldOf(&camera);
    CView view = ViewOf(camera);
    CView savedView = view;
    CopyPosition(camera, savedPosition);
    matrix4 matrix;
    view.GetMatrix(&matrix);
    matrix4 savedMatrix = matrix;
    CGeometry* geometry = m_geometry;
    if (Snapshot) {
        if (geometry) {
            if (!snapshot && targets.size()) {
                x_printf__FPCce("Portal: *****************************************************\n");
                if (CSnapshotEffect_InTextureRender() == 1 && geometry->m_mesh) {
                    CSnapshotTexture* texture = GetTextureFromMaterial__16CMaterialManagerCFiii(_g_pMaterialManager, GetMaterial__9CGeometryFv(geometry), 0, 0);
                    if (texture) {
                        XResolution = texture->Width();
                        YResolution = texture->Height();
                    } else {
                        x_printf__FPCce("Portal: Snapshot portal geometry has no texture\n");
                        return;
                    }
                    x_printf__FPCce("Portal: Snapshot portal will render to texture (%ix%i)\n", XResolution, YResolution);
                }
                GetPictureSize__15CSnapshotEffectFPiPi(&XResolution, &YResolution);
                snapshotTexture = new CSnapshotTexture;
                SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(snapshotTexture, VRAM_GetRenderTargetBitmapFormat__Fv(), XResolution, YResolution);
                x_printf__FPCce("Portal: Snapshot portal being created (%ix%i)\n", XResolution, YResolution);
                VRAM_RegisterRenderTarget__FR8x_bitmapi(snapshotTexture, 0);
                snapshot = Alloc__15CSnapshotEffectFP8x_bitmap(snapshotTexture);
                word656 = snapshot->Texture();
                snapshot->isPortal = 1;
                if (geometry) {
                    CMesh* mesh = geometry->m_mesh;
                    if (mesh) {
                        if (CSnapshotEffect_InTextureRender() == 1) {
                            CSnapshotTexture* texture = GetTextureFromMaterial__16CMaterialManagerCFiii(_g_pMaterialManager, GetMaterial__9CGeometryFv(geometry), 0, 0);
                            snapshot->SetBaseTexture(texture);
                        }
                        if (mesh->m_kind == 2) {
                            word656 = snapshot->BlendedTexture();
                            ForceMaterial__9CGeometryFi(geometry, word656);
                        } else if (mesh->m_kind == 1) {
                            word656 = snapshot->Texture();
                            ForceMaterial__9CGeometryFi(geometry, word656);
                        }
                    }
                    x_printf__FPCce("Portal: *****************************************************\n");
                }
                if (_g_pMaterialManager)
                    CMaterialManager_DeferredPreRender(_g_pMaterialManager);
                CActor::Render();
                if (_g_pMaterialManager)
                    _g_pMaterialManager->DeferredRender(1, 1);
            }
            snapshot->BeginSnapshot();
            if (targets.size()) {
                vector3 targetPosition = CopyOfPosition(__rf__17safe_ptrCFv(&targets.front()));
                radian3 angles;
                __rf__17safe_ptrCFv(&targets.front())->GetRotations(&angles);
                matrix4 targetMatrix;
                Identity(targetMatrix);
                Rotate(targetMatrix, angles);
                if (_g_pFogManager) {
                    _g_pFogManager->Update();
                    ENG_SetFogStateLocked__Fi(1);
                }
                CView snapshotView;
                CCamera* snapshotCamera = &snapshot->camera;
                ObjectToWorldOf(snapshotCamera);
                snapshotView = ViewOf(*snapshotCamera);
                snapshotView.SetViewport(0, 0, snapshotTexture->Width(), snapshotTexture->Height());
                snapshotView.SetXFOV(XFOV);
                snapshotView.SetPixelSize(snapshotView.CalculatePixelSizeForYFOV(YFOV));
                snapshotView.SetMatrix(targetMatrix);
                ViewOf(*snapshotCamera) = snapshotView;
                snapshotCamera->SetPosition(targetPosition);
                CCamera* savedCamera = m_level->m_renderCamera;
                m_level->m_renderCamera = snapshotCamera;
                snapshotCamera->m_renderKind = 3;
                BeginRender__6CLevelFP7CCamera(m_level, snapshotCamera);
                snapshot->BeginRender();
                m_level->EndRender(snapshotCamera);
                snapshotCamera->m_renderKind = 0;
                if (_g_pFogManager)
                    ENG_SetFogStateLocked__Fi(0);
                m_level->m_renderCamera = savedCamera;
                BeginRender__6CLevelFP7CCamera(m_level, &camera);
            }
            if (_g_pFogManager) {
                _g_pFogManager->Update();
                ENG_SetFogStateLocked__Fi(1);
            }
            SetRendered(1);
            if (_g_pMaterialManager)
                CMaterialManager_DeferredPreRender(_g_pMaterialManager);
            snapshot->BeginGeometry();
            CActor::Render();
            if (_g_pMaterialManager)
                _g_pMaterialManager->DeferredRender(1, 1);
            snapshot->EndGeometry();
            SetRendered(0);
            if (_g_pFogManager)
                ENG_SetFogStateLocked__Fi(0);
            snapshot->EndSnapshot();
        }
    } else if (Mirror) {
        vector3 normal;
        plane = GetPlaneByName__16CSplittingPlanesCFPCc(planes, m_name);
        if (plane) {
            renderer->DisablePlane(plane->word24, plane->word32);
            normal.x = plane->x;
            normal.y = plane->y;
            normal.z = plane->z;
        } else {
            x_printf__FPCce("PORTAL: Unable to find plane '%s'\n", m_name.c_str());
        }
        int winding = ENG_GetBackfaceWinding__Fv();
        if (winding == 1)
            ENG_SetBackfaceWinding__F16qbackfacewinding(2);
        else if (winding == 2)
            ENG_SetBackfaceWinding__F16qbackfacewinding(1);
        ENG_SetCullMode__F9qcullmodei(ENG_GetBackfaceWinding__Fv(), 1);
        PsMatrix mirror;
        BuildMirrorMatrix__FR7matrix4RC7vector3RC7vector3(mirror, portalPosition, normal);
        vector3 mirrored;
        mirrored = mirror.Transform(position);
        Translate(matrix, savedPosition);
        AssignTo(&matrix, Product(mirror, matrix));
        view.SetMatrix(matrix);
        view.SetMatrixLocked(1);
        ViewOf(camera) = view;
        camera.m_renderKind = 2;
        CCamera* savedCamera = m_level->m_renderCamera;
        m_level->m_renderCamera = &camera;
        SetPortalPosition(camera, mirrored);
        BeginRender__6CLevelFP7CCamera(m_level, &camera);
        m_level->Render(&camera);
        m_level->EndRender(&camera);
        camera.m_renderKind = 0;
        SetPortalPosition(camera, vector3(0.0f, 0.0f, 0.0f));
        m_level->m_renderCamera = savedCamera;
        savedView.SetMatrix(savedMatrix);
        ViewOf(camera) = savedView;
        camera.SetPosition(position);
        BeginRender__6CLevelFP7CCamera(m_level, &camera);
        ENG_SetBackfaceWinding__F16qbackfacewinding(winding);
        ENG_SetCullMode__F9qcullmodei(ENG_GetBackfaceWinding__Fv(), 1);
        if (plane)
            renderer->EnablePlane(plane->word24, plane->word32);
    } else {
        if (targetPlanes)
            plane = GetPlaneByName__16CSplittingPlanesCFPCc(targetPlanes, __rf__17safe_ptrCFv(&targets.front())->m_name);
        if (plane && targetRenderer)
            targetRenderer->DisablePlane(plane->word24, plane->word32);
        radian3 turn;
        vector3 newPosition;
        vector3 targetPosition = CopyOfPosition(__rf__17safe_ptrCFv(&targets.front()));
        radian3 angles;
        radian3 targetAngles;
        radian3 cameraAngles;
        __rf__17safe_ptrCFv(&targets.front())->GetRotations(&targetAngles);
        GetRotations(&angles);
        camera.GetRotations(&cameraAngles);
        turn = targetAngles;
        turn.x -= angles.x;
        turn.y -= angles.y;
        turn.z -= angles.z;
        PsMatrix through;
        PsMatrix half;
        PsMatrix pitch;
        Identity(half);
        RotateY(half, 3.1415927f);
        Identity(pitch);
        RotateX(pitch, cameraAngles.x);
        Identity(through);
        Rotate(through, turn);
        through *= half;
        PreTranslate(through, Difference(savedPosition, portalPosition));
        CopyPosition(camera, position);
        newPosition = targetPosition + Translation(through);
        Rotate(matrix, turn);
        matrix = Product(half, matrix);
        view.SetMatrix(matrix);
        ViewOf(camera) = view;
        camera.SetPosition(newPosition);
        CCamera* savedCamera = m_level->m_renderCamera;
        m_level->m_renderCamera = &camera;
        camera.m_renderKind = 1;
        SetPortalPosition(camera, newPosition);
        BeginRender__6CLevelFP7CCamera(__rf__17safe_ptrCFv(&targets.front())->m_level, &camera);
        __rf__17safe_ptrCFv(&targets.front())->m_level->Render(&camera);
        __rf__17safe_ptrCFv(&targets.front())->m_level->EndRender(&camera);
        RigForCrossPortalActors();
        RenderCrossPortalActors__14CPortalManagerFv(manager);
        UnRigForCrossPortalActors();
        camera.m_renderKind = 0;
        SetPortalPosition(camera, vector3(0.0f, 0.0f, 0.0f));
        m_level->m_renderCamera = savedCamera;
        savedView.SetMatrix(savedMatrix);
        ViewOf(camera) = savedView;
        camera.SetPosition(position);
        BeginRender__6CLevelFP7CCamera(__rf__17safe_ptrCFv(&targets.front())->m_level, &camera);
        BeginRender__6CLevelFP7CCamera(m_level, &camera);
    }
    if (plane && targetRenderer)
        targetRenderer->EnablePlane(plane->word24, plane->word32);
}

const CProperty CPortal::m_MemberProperties[] = {
    {"Status", 8, 0x268, 0},
    {"Mirror", 8, 0x26C, 0},
    {"Snapshot", 8, 0x270, 0},
    {"XFOV", 13, 0x294, 0},
    {"YFOV", 13, 0x298, 0},
    {"XResolution", 4, 0x2A0, 0},
    {"YResolution", 4, 0x2A4, 0},
    {"po_t", 13, 0x2A8, 0},
    {"po_n", 15, 0x2B4, 0},
    {"po_l", 15, 0x2B8, 0},
    {"po_f", 4, 0x2BC, 0},
    {0, 0, 0, 0},
};

extern "C" {
// CPortal::BuildThroughMatrices: the matrices that take a point through the portal and back.
extern "C" void BuildThroughMatrices__7CPortalFv(CPortal* self) {
    CActor* target = self->Target();
    matrix4 turn;
    Identity(turn);
    RotateY(turn, 3.1415927f);
    Identity(self->through);
    vector3 scale = self->m_scale;
    vector3 targetScale = target->m_scale;
    self->SetScale(1.0f, 1.0f, 1.0f);
    target->SetScale(1.0f, 1.0f, 1.0f);
    const matrix4& targetMatrix = ObjectToWorldOf(target);
    self->through *= targetMatrix;
    self->through *= turn;
    self->through *= WorldToObjectOf(self);
    Identity(self->throughBack);
    self->throughBack = self->through;
    Invert(self->throughBack);
    self->SetScale(scale);
    target->SetScale(targetScale);
}

int InFrontOfPortal__7CPortalFRC7vector3f(const CPortal* self, const vector3& point, float distance) {
    vector3 origin(0.0f, 0.0f, 0.0f);
    if (distance != 0.0f)
        origin += self->BackwardInWorld() * distance;
    const vector3& position = self->m_position;
    origin += position;
    vector3 offset;
    offset = point;
    offset -= origin;
    return DotProduct(self->ForwardInWorld(), offset) < 0.0f;
}

void AddActorToMonitor__7CPortalFP6CActorf(CPortal* self, CActor* actor, float distance) {
    if (self->targets.size()) {
        CNearbyActorInfo* info = Add__52CActorInfoList_6CActor_Q27CPortal16CNearbyActorInfo_FP6CActor(&self->nearbyActors, actor);
        info->distance = distance;
        info->isInFront = InFrontOfPortal__7CPortalFRC7vector3f(self, actor->m_position, distance);
        BuildThroughMatrices__7CPortalFv(self);
        self->CalculateRotationThroughPortal();
    }
}

void UpdateNearbyActors__7CPortalFf(CPortal* self, float) {
    CNearbyActorList::iterator i;
    i = self->nearbyActors.begin();
    while (i != self->nearbyActors.end()) {
        bool moved = false;
        CActor* actor = infoListActor(i);
        if (!actor)
            continue;
        CNearbyActorInfo* info = infoListInfo(i);
        int wasInFront = info->isInFront;
        info->isInFront = InFrontOfPortal__7CPortalFRC7vector3f(self, actor->m_position, info->distance);
        if (wasInFront && !info->isInFront) {
            MoveActorThroughPortal__7CPortalFP6CActor(self, actor);
            moved = true;
        }
        if (moved)
            i = self->nearbyActors.erase(i);
        else
            ++i;
    }
}
}

// Turns a vector around the vertical axis.
inline void RotateY(vector3& v, float angle) {
    float sine, cosine;
    x_sincos__FfRfRf(angle, sine, cosine);
    float x = cosine * v.x + sine * v.z;
    v.z = cosine * v.z - sine * v.x;
    v.x = x;
}
inline vector3 operator*(const vector3& v, const matrix4& m) {
    return vector3(m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z + m.M[3][0],
                  m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z + m.M[3][1],
                  m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z + m.M[3][2]);
}
// The dynamic cast of the game.
inline bool IsType(const CTypeInfo* wanted, const CTypeInfo* type) {
    bool is = false;
    if (wanted == type || (type && CActor::dynamic_cast_type_is_in_hierarchy(wanted, type->m_parent)))
        is = true;
    return is;
}
inline CPortal* CastToPortal(CActor* actor) {
    CPortal* portal;
    if (!IsType(&CPortal::m_dynamic_cast_info, actor->dynamic_cast_info()))
        portal = 0;
    else
        portal = static_cast<CPortal*>(actor);
    return portal;
}
inline CPortal* ToPortal(const ActorPtr& pointer) {
    CPortal* portal = 0;
    CActor* actor = pointer;
    if (actor)
        portal = CastToPortal(actor);
    return portal;
}

extern "C" void MoveActorThroughPortal__7CPortalFP6CActor(CPortal* self, CActor* actor) {
    CActor* target = self->Target();
    if (target) {
        actor->HandleImpendingPortalCrossing(self);
        if (InterLevelPortal__7CPortalCFv(self)) {
            RemoveCrossPortalActor__14CPortalManagerFP6CActor(self->m_level->m_portalManager, actor);
            self->m_level->RemoveActor(actor);
            self->Target()->m_level->AddActor(actor, 0);
        }
        vector3 position;
        position = actor->m_position;
        position = actor->m_position * self->through;
        actor->SetPosition(position);
        radian3 rotation = AnglesOf(actor);
        rotation.y += self->rotationThroughPortal;
        actor->SetRotations(rotation);
        vector3 velocity;
        velocity = VelocityOf(actor);
        RotateY(velocity, self->rotationThroughPortal);
        SetVelocity(actor, velocity);
        vector3 direction;
        direction = actor->m_movement;
        RotateY(direction, self->rotationThroughPortal);
        SetMovement(actor, direction);
        if (ToPortal(self->targets.front()))
            ReceiveActor__7CPortalFP6CActorRC7CPortal(ToPortal(self->targets.front()), actor, *self);
        actor->HandlePortalCrossed(self, target);
        CCamera* camera = static_cast<CCamera*>(self->m_level->Camera(0));
        if (!camera)
            camera = static_cast<CCamera*>(self->Target()->m_level->Camera(0));
        if (camera)
            camera->ActorCrossedPortal(actor, self, target);
        TriggerCausesDueToActorCrossing__7CPortalFP6CActor(self, actor);
    }
    if (self->automaticDistance != 0.0f)
        DoAutomaticManagementAfterActorMovedThroughPortal__7CPortalFP6CActor(self, actor);
}

extern "C" void TriggerCausesDueToActorCrossing__7CPortalFP6CActor(CPortal* self, CActor* actor) {
    if (InterLevelPortal__7CPortalCFv(self)) {
        // INFERRED: which causes to trigger in the level of this portal and in the level of the target.
        int here = 0;
        int there = 0;
        if (IsKind(actor, 8)) {
            here |= 8;
            there |= 1;
        }
        if (IsKind(actor, 0x1000)) {
            here |= 16;
            there |= 2;
        }
        if (!self->m_level->Player(0) && !self->m_level->Camera(0)) {
            here |= 32;
            there |= 4;
        }
        if (here)
            TriggerLinks__6CLevelFsP6CActorPCv(self->m_level, 28, actor, here);
        if (there)
            TriggerLinks__6CLevelFsP6CActorPCv(self->Target()->m_level, 28, actor, there);
    }
}

// A portal to draw: its depth as the key, and its place in the list of portals.
struct SortObject {
    int key;
    int portal;
};

extern "C" { void sortReserve(Vector<SortObject>*, int); void sortPushBack(Vector<SortObject>*, const SortObject&); void sortClear(Vector<SortObject>*); }
extern "C" void RadixSort__20CPortalManagerHelperFRQ25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__(CPortalManagerHelper*, Vector<SortObject>& objects);

extern const char lbl_802691D8[] = "PORTAL: Creating GameCube Portal Manager\n";  // for the constructor of CPortalManager below

// CPortalManagerHelper::Render: draws the portals from the farthest to the nearest.
int CPortalManagerHelper::Render(CCamera& camera) {
    if (portals->size() == 0)
        return 1;
    ObjectToWorldOf(&camera);
    CView view = ViewOf(camera);
    Vector<SortObject> objects = Allocator();
    sortReserve(&objects, portals->last - portals->first);
    int i;
    for (i = 0; i < portals->size(); i++) {
        PsMatrix matrix;
        vector3 position;
        matrix = Product(ObjectToWorldOf(&camera), ObjectToWorldOf((*portals)[i]));
        position = matrix.Transform((*portals)[i]->m_position);
        SortObject object;
        object.portal = i;
        object.key = (int)(position.z * 10000.0f + 10000000.0f);
        sortPushBack(&objects, object);
    }
    RadixSort__20CPortalManagerHelperFRQ25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__(this, objects);
    m_WorldDepth__14CPortalManager++;
    for (i = 0; i < objects.size(); i++)
        (*portals)[objects[i].portal]->Render(camera, m_WorldDepth__14CPortalManager);
    m_WorldDepth__14CPortalManager--;
    sortClear(&objects);
    return 0;
}

// Sorts by the low 24 bits of the key, two bits at a time.
extern "C" void RadixSort__20CPortalManagerHelperFRQ25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__(CPortalManagerHelper*, Vector<SortObject>& objects) {
    int shift = 0;
    SortObject empty = {0, 0};
    Vector<SortObject> buckets(64, empty, Allocator());
    int counts[4];
    int count = objects.last - objects.first;
    x_memset__FPvii(counts, 0, 16);
    int i;
    int bucket;
    for (int pass = 0; pass < 12; pass++) {
        for (i = 0; i < count; i++) {
            bucket = (objects[i].key >> shift) & 3;
            buckets[bucket * 16 + counts[bucket]] = objects[i];
            counts[bucket]++;
        }
        int next = 0;
        for (bucket = 3; bucket >= 0; bucket--) {
            for (i = 0; i < counts[bucket]; i++) {
                objects[next] = buckets[bucket * 16 + i];
                next++;
            }
            counts[bucket] = 0;
        }
        shift += 2;
    }
}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_8026920C[] = "Blocking on an async load for CRC=%x.\n";
// Constants of functions that the original linker removed; nothing reads them.
extern const float lbl_80269234[] = {0.0f, 0.0f, 0.0f, 90.0f};

#pragma interface

extern "C" {

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void SetAutomaticPortalsEnabled__7CPortalFi(int value) { lbl_802A630C = value; }

}

// Name INFERRED (not recovered): describes what the code does.
inline void CPortal::TurnOff() {
    if (m_level->Player(0))
        CActor::TurnOff();
}

inline void CPortal::HandleFingeredActor(CActor* actor) {
    if (actor == this) {
        clearTargets(&targets);
        clear__Q25x_std156list_Q25x_std54pair_17safe_ptr_6CActor__Q27CPortal16CNearbyActorInfo__Q25x_std75allocator_Q25x_std54pair_17safe_ptr_6CActor__Q27CPortal16CNearbyActorInfo___Fv(&nearbyActors);
    } else if (actor) {
        SetTarget(actor);
        BuildThroughMatrices__7CPortalFv(this);
        CalculateRotationThroughPortal__7CPortalFv(this);
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CPortal::V98(matrix4*, unsigned char) {}
inline void CPortal::PreProcess(matrix4*, unsigned char) {}
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CPortal::V100(CCamera&, unsigned char) {}
inline void CPortal::PostProcess(unsigned char) {}
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void CPortal::V103(unsigned char) {}

extern "C" {

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void PreRenderEnd__7CPortalFR7CCameraUc(CPortal* self, CCamera& camera, unsigned char pass) {
    const vector3& scale = self->m_scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass <= 1 && (self->targets.size() || self->Mirror) && self->m_isActive)
        self->V100(camera, pass);
}

inline void PostRender__7CPortalFR7CCameraUc(CPortal* self, CCamera*, unsigned char pass) {
    const vector3& scale = self->m_scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass <= 1 && (self->targets.size() || self->Mirror) && self->m_isActive)
        self->PostProcess(pass);
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline void PostPostRender__7CPortalFR7CCameraUc(CPortal* self, CCamera*, unsigned char pass) {
    const vector3& scale = self->m_scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass <= 1 && (self->targets.size() || self->Mirror) && self->m_isActive)
        self->V103(pass);
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline int WillRender__7CPortalFv(CPortal* self) {
    if (self->targets.size() && ((self->targets.front().Exists() && self->Target() != self) || self->Snapshot || self->Mirror) && self->m_isActive)
        return 1;
    return 0;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline int IsSnapshot__7CPortalCFv(const CPortal* self) { return self->Snapshot; }
}

inline void CPortal::RigForCrossPortalActors() {}
inline void CPortal::UnRigForCrossPortalActors() {}

inline int CPortal::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        found = 1;
        if (parser == "po_l")
            ChangeToDataFileName__5CGameCFRQ25x_std6string(_g_Game, targetLevel);
    } else if (CActor::ParseProperty(parser)) {
        found = 1;
    }
    return found;
}

extern "C" {

inline void CalculateRotationThroughPortal__7CPortalFv(CPortal* self) {
    self->CalculateRotationThroughPortal();
}

inline void RemoveActorToMonitor__7CPortalFP6CActor(CPortal* self, CActor* actor) { Erase__52CActorInfoList_6CActor_Q27CPortal16CNearbyActorInfo_FPC6CActor(&self->nearbyActors, actor); }

inline void ReceiveActor__7CPortalFP6CActorRC7CPortal(CPortal*, CActor*, const CPortal&) {}

inline int InterLevelPortal__7CPortalCFv(const CPortal* self) {
    int different = 0;
    if (self->Target()) {
        const CLevel* level = self->m_level;
        if (level != self->Target()->m_level)
            different = 1;
    }
    return different;
}

}

inline CPortalManager::CPortalManager(CLevel* newLevel) : crossActors(Allocator()) {
    setupManager(this);
    level = newLevel;
    x_printf__FPCce(lbl_802691D8);
    helper = __ct__23CPS2PortalManagerHelperFP14CPortalManagerP6CLevel(CGameClassAllocator::operator new(144), this, newLevel);
}

inline CPortalManager::~CPortalManager() {
    delete helper;
    ClearCrossPortalActors__14CPortalManagerFv(this);
}

extern "C" {
inline void setupManager(CPortalManager*) {}

inline int Add__14CPortalManagerFP7CPortal(CPortalManager* self, CPortal* portal) {
    if (self->helper)
        return Add__20CPortalManagerHelperFP7CPortal(self->helper, portal);
    return 0;
}

inline int PreRender__14CPortalManagerFR7CCamera(CPortalManager* self, CCamera& camera) {
    ActorPtr* actor = self->crossActors.begin();
    while (actor != self->crossActors.end()) {
        if (!actor->target) {
            actor = actorVectorErase(&self->crossActors, actor);
        } else {
            __rf__17safe_ptrCFv(actor++)->SetRendered(0);
        }
    }
    int rendered = 0;
    if (self->helper) {
        rendered = self->helper->PreRender(camera);
        if (rendered == 1)
            RenderCrossPortalActors__14CPortalManagerFv(self);
    }
    return rendered;
}

// Name INFERRED (not recovered): describes what the code does.
inline void PostPreRender__14CPortalManagerFR7CCamera(CPortalManager*) {}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline int PreRenderEnd__14CPortalManagerFR7CCamera(CPortalManager* self, CCamera& camera) {
    int result = 0;
    if (self->helper)
        result = self->helper->PreRenderEnd(camera);
    return result;
}

inline int Render__14CPortalManagerFR7CCamera(CPortalManager* self, CCamera& camera) {
    int rendered = 0;
    if (self->helper) {
        rendered = self->helper->Render(camera);
        if (rendered == 1)
            RenderCrossPortalActors__14CPortalManagerFv(self);
    }
    return rendered;
}

inline void PostRender__14CPortalManagerFR7CCamera(CPortalManager*, CCamera&) {}

inline int PostPostRender__14CPortalManagerFR7CCamera(CPortalManager* self, CCamera& camera) {
    int rendered = 0;
    if (self->helper) {
        rendered = self->helper->PostPostRender(camera);
        if (rendered == 1)
            RenderCrossPortalActors__14CPortalManagerFv(self);
    }
    return rendered;
}

inline unsigned char GetWorldDepth__14CPortalManagerFv() { return m_WorldDepth__14CPortalManager; }
inline void IncrementWorldDepth__14CPortalManagerFv() { m_WorldDepth__14CPortalManager++; }
inline void DecrementWorldDepth__14CPortalManagerFv() { m_WorldDepth__14CPortalManager--; }

inline CPortal* CreatePortalActor__14CPortalManagerFPCcPCcPCc(CPortalManager* self, const char* type, const char* name, const char* values) {
    return self->helper ? self->helper->CreatePortalActor(type, name, values) : 0;
}

inline void AddCrossPortalActor__14CPortalManagerFP6CActor(CPortalManager* self, CActor* actor) {
    if (actor && find_P17safe_ptr_6CActor__P6CActor___5x_stdFP17safe_ptr_6CActor_P17safe_ptr_6CActor_RCP6CActor(self->crossActors.begin(), self->crossActors.end(), actor) == self->crossActors.end())
        addTarget(&self->crossActors, ActorPtr(actor));
}

inline void RemoveCrossPortalActor__14CPortalManagerFP6CActor(CPortalManager* self, CActor* actor) {
    ActorPtr* i = self->crossActors.begin();
    while (i != self->crossActors.end()) {
        if (i->target == actor) {
            actorVectorErase(&self->crossActors, i);
            return;
        }
        i++;
    }
}

inline void ClearCrossPortalActors__14CPortalManagerFv(CPortalManager* self) {
    while (!self->crossActors.empty())
        pop_back__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___Fv(&self->crossActors);
}

inline void RenderCrossPortalActors__14CPortalManagerFv(CPortalManager* self) {
    CMaterialManager_DeferredPreRender(_g_pMaterialManager);
    for (ActorPtr* i = self->crossActors.begin(); i != self->crossActors.end(); i++) {
        CActor* actor = *i;
        if (actor) {
            actor->SetRendered(1);
            actor->Render();
        }
    }
    _g_pMaterialManager->DeferredRender(1, 1);
}

}

inline CPortalManagerHelper::CPortalManagerHelper(CPortalManager* newManager, CLevel* newLevel) {
    portals = new Vector<CPortal*>(Allocator());
    level = newLevel;
    manager = newManager;
}

inline CPortalManagerHelper::~CPortalManagerHelper() {
    while (portals->size())
        Remove__20CPortalManagerHelperFP7CPortal(this, (*portals)[portals->size() - 1]);
    delete portals;
    portals = 0;
}

extern "C" {
inline int Add__20CPortalManagerHelperFP7CPortal(CPortalManagerHelper* self, CPortal* portal) {
    if (portalFind(self->portals->begin(), self->portals->end(), portal) != self->portals->end())
        return 0;
    portalPushBack(self->portals, portal);
    return 1;
}

inline int Remove__20CPortalManagerHelperFP7CPortal(CPortalManagerHelper* self, CPortal* portal) {
    CPortal** found = portalFind(self->portals->begin(), self->portals->end(), portal);
    Vector<CPortal*>& portals = *self->portals;
    if (found == portals.end())
        return 0;
    erase__Q25x_std48vector_P7CPortal_Q25x_std20allocator_P7CPortal__FPP7CPortal(&portals, found);
    return 1;
}

}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline int CPortalManagerHelper::PreRender(CCamera&) { return 0; }
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline int CPortalManagerHelper::PreRenderEnd(CCamera&) { return 0; }
inline int CPortalManagerHelper::PostPostRender(CCamera&) { return 0; }

inline CPortal* CPortalManagerHelper::CreatePortalActor(const char* type, const char* name, const char* values) {
    return new CPortal(type, name, values, manager);
}


inline CAutomaticPortalState::CAutomaticPortalState() : state(0), updates(0) {}
