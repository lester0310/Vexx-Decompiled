// Portal.cpp, 0x800E25E4 - 0x800E80A4.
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
struct CScene { char pad0[144]; CSceneTree* tree; };            // INFERRED
struct CLevelBase {
    char pad0[44];
    const char* name;                                           // 44
    char pad48[124];
    CActorTree* actors;                                         // 172
    char pad176[188];
    CCamera* camera;                                            // 364, INFERRED: the camera that renders
    char pad368[40];
    CScene* scene;                                              // 408
    char pad412[56];
    CPortalManager* portalManager;                              // 468
    char pad472[388];
};
struct CLevel : CLevelBase {
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5(); virtual void V6();
    virtual void SetIsPortalTarget(int is);                     // 7
    virtual void HandlePortalOpening(CPortal* portal, const char* fileName);          // 8, INFERRED
    virtual void V9();
    virtual void Render(CCamera* camera);                       // 10, INFERRED
};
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
extern const char lbl_802AC690[], lbl_802AC650[];               // the virtual functions of CPortal and CPortalManagerHelper
extern const CTypeInfo lbl_802A6310;                               // the type information of CPortal
extern int lbl_802A630C;
extern unsigned char lbl_802A6308;                              // the number of portals that the view went through

void* __nw__FUi(unsigned int);
void* __nw__19CGameClassAllocatorUi(unsigned int);
CPortalManagerHelper* __ct__23CPS2PortalManagerHelperFP14CPortalManagerP6CLevel(void*, CPortalManager*, CLevel*);     // constructor of the GameCube helper
void __dl__19CGameClassAllocatorPv(void*);
void __builtin_delete(void*);
int x_printf__FPCce(const char*, ...);
float x_ModAngle2__Ff(float);
void* x_memset__FPvii(void*, int, int);

void Update__6CActorFf(CActor*, float);
void SetRendered__6CActorFi(CActor*, int);
void TurnOff__6CActorFv(CActor*);                                      // CActor::TurnOff
int ParseProperty__6CActorFR15CTextFileParser(CActor*, CTextFileParser*);                     // CActor::ParseProperty
CActor* Player__6CLevelCFi(const CLevel*, int);
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser*, void*, const CProperty*);
void ChangeToDataFileName__5CGameCFRQ25x_std6string(CGame*, String&);
radian3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
void CMaterialManager_DeferredPreRender(CMaterialManager*);

// x_std::vector<safe_ptr<CActor> >
void fn_802442F8(Vector<ActorPtr>*);                            // pop_back
ActorPtr* actorVectorErase(Vector<ActorPtr>*, ActorPtr*);       // erase
ActorPtr* fn_8023F010(ActorPtr*, ActorPtr*, CActor* const&);    // find
CActor* __rf__17safe_ptrCFv(const ActorPtr*);

// CActorInfoList<CActor, CPortal::CNearbyActorInfo>
void fn_80244584(CNearbyActors*);                               // clear
void fn_80243C80(CNearbyActors*, CActor*);                      // INFERRED: Erase
void infoListReduce(CNearbyActors*);                            // Reduce

// x_std::vector<CPortal*>
void fn_80244704(Vector<CPortal*>*, CPortal**);                 // erase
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
int fn_800E7F50(CPortalManagerHelper*, CPortal*);
}

inline radian3 CActor::Angles() const { return usesQuaternion ? BuildAngles__15CSchizoRotationFRC10quaternion(rotation) : angles; }

extern "C" {
CLevel* FindLevelByFileName__5CGameCFPCc(CGame*, const char*);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
struct CActorByName { CActor* actor; void Next() { actor = actor->nextOfName; } };
CActorByName FirstActorByName__10CActorTreeCFPCc(CActorTree*, const char*, ...);
vector3 UnscaledLocalPosition__6CActorCFRC7vector3(const CActor*, const vector3&);
vector3 LocalPosition__6CActorCFRC7vector3(const CActor*, const vector3&);
const CBounds* Bounds__6CActorCFv(const CActor*);                      // INFERRED: the bounds of the geometry
void ForceMaterial__9CGeometryFi(void* geometry, int);
void RemoveEffect__15CPostProcessingFPQ215CPostProcessing7CEffect(void* postProcessing, CSnapshotEffect*);       // INFERRED: takes the effect off the list
extern void* _s_pPostProcessing__15CPostProcessing;
void unrefTexture(CSnapshotTexture*);
void RemoveCrossPortalActor__14CPortalManagerFP6CActor(CPortalManager*, CActor*);
void AddCrossPortalActor__14CPortalManagerFP6CActor(CPortalManager*, CActor*);
void fn_800E77EC(CPortal*, CActor*);
void fn_800E6308(CPortal*, CActor*, float);
void SetAllowsOthersToUpdate__6CLevelFi(CLevel*, int);
void SetUpdated__6CLevelFi(CLevel*, int);
void CLevel_SetPendingReload(CLevel*, int);
CActor* Camera__6CLevelCFi(const CLevel*, int);
void PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo(CGame*, const CLevelCreationInfo&);
int fn_800442D8(CGame*);                                        // INFERRED: the number of levels that still have to load
void Setup__6CActorFv(CActor*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
vector3 BackwardInWorld__6CActorCFv(const CActor*);
vector3 ForwardInWorld__6CActorCFv(const CActor*);
CNearbyActorInfo* fn_80243AEC(CNearbyActors*, CActor*);         // INFERRED: Add
CActor* infoListActor(const CNearbyActorList::iterator&);
CNearbyActorInfo* infoListInfo(const CNearbyActorList::iterator&);
void MoveActorThroughPortal__7CPortalFP6CActor(CPortal*, CActor*);
int InterLevelPortal__7CPortalCFv(const CPortal*);
void TriggerLinks__6CLevelFsP6CActorPCv(CLevel*, int cause, CActor*, const int& flags);   // INFERRED: triggers the causes of a kind
void x_sincos__FfRfRf(float, float&, float&);
matrix4 fn_802213BC(const matrix4&, const matrix4&);           // the product
void SetScale__6CActorFfff(CActor*, float, float, float);                // SetScale
void SetScale__6CActorFRC7vector3(CActor*, const vector3&);
int IsInHierarchy(const CTypeInfo*, const CTypeInfo*) __asm__("dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type");
void RemoveActor__6CLevelFP6CActor(CLevel*, CActor*);
int AddActor__6CLevelFP6CActorP6CActor(CLevel*, CActor*, CActor* parent);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void SetRotations__6CActorFRC7radian3(CActor*, const radian3&);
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
inline bool IsNearPortalPlane(float distance) { return Abs(distance) <= 0.5f; }

inline void matrix4::operator*=(const matrix4& other) { *this = fn_802213BC(*this, other); }
inline void matrix4::RotateY(float angle) {
    if (angle != 0.0f) {
        float sine, cosine;
        x_sincos__FfRfRf(angle, sine, cosine);
        matrix4 rotation;
        rotation.rows[0][1] = rotation.rows[0][3] = rotation.rows[1][0] = rotation.rows[1][2] = rotation.rows[1][3] = rotation.rows[2][1] = rotation.rows[2][3] = rotation.rows[3][0] = rotation.rows[3][1] = rotation.rows[3][2] = 0.0f;
        rotation.rows[1][1] = rotation.rows[3][3] = 1.0f;
        rotation.rows[0][0] = cosine;
        rotation.rows[2][0] = sine;
        rotation.rows[0][2] = -sine;
        rotation.rows[2][2] = cosine;
        *this = fn_802213BC(rotation, *this);
    }
}
// Gauss-Jordan elimination with row pivots, as in fn_8018d5ec.
inline bool matrix4::Invert() {
    float work_space[4][8];
    float a;
    int j, jr, k, pivot;
    int i, row[4];

    for (j = 0; j < 4; j++) {
        float* w = work_space[j];
        const float* m = rows[j];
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
        rows[j][0] = work_space[jr][4];
        rows[j][1] = work_space[jr][5];
        rows[j][2] = work_space[jr][6];
        rows[j][3] = work_space[jr][7];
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
    if (Snapshot && geometry)
        ForceMaterial__9CGeometryFi(geometry, -1);
    while (targets.size())
        fn_802442F8(&targets);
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
        level = self->level;
    }
    if (level) {
        const char* name;
        if (!self->targetName.Length()) {
            text = self->name;
            name = text;
        } else {
            name = self->targetName.data;
        }
        for (CActorByName i = FirstActorByName__10CActorTreeCFPCc(level->actors, name); !found && i.actor; i.Next()) {
            if (i.actor != self)
                found = i.actor;
        }
        if (!found)
            LogWarning__5CGameFPCce(game, "Could not find automatic portal target actor '%s'", name);
    }
    return found;
}

inline void CPortal::OpenAutomaticPortal(CActor* actor) {
    HandleFingeredActor(actor);
    HandleEvent(6, 0, "Opened");
}

inline void CPortal::CloseAutomaticPortal() {
    HandleFingeredActor(this);
    HandleEvent(6, 0, "Closed");
}

extern "C" int ActorIsCloseToCrossing__7CPortalCFRC6CActor(const CPortal* self, const CActor* actor, const CActor* camera) {
    int close = 0;
    vector3 unscaled = UnscaledLocalPosition__6CActorCFRC7vector3(self, actor->position);
    vector3 local = LocalPosition__6CActorCFRC7vector3(self, actor->position);
    if (IsNearPortalPlane(unscaled.z)) {
        const CBounds* bounds = Bounds__6CActorCFv(self);
        if (bounds) {
            float x = bounds->size.x * 0.5f;
            float y = bounds->size.y * 0.5f;
            float left = bounds->center.x - x;
            float bottom = bounds->center.y - y;
            float right = bounds->center.x + x;
            float top = bounds->center.y + y;
            if (InRange(local.x, left, right) && InRange(local.y, bottom, top))
                close = 1;
        } else {
            LogWarning__5CGameFPCce(_g_Game, "Portal did not have necessary bounds information.");
        }
    }
    if (close && camera)
        close = LocalPosition__6CActorCFRC7vector3(self, camera->position).z >= 0.0f;
    return close;
}

// Strings of messages that left no code. The second one is used below.
extern const char lbl_80268E8C[] = "Portal closes while opening";
extern const char lbl_80268EA8[] = "Retrying level load for target portal in level: %s\n";
extern const char lbl_80268EDC[] = "Portal closes while waiting";

inline bool IsNegative(float value) { return value < 0.0f; }
inline int CPortal::ActorIsNear(const CActor* actor, float factor) const {
    int near = 0;
    if (!actor->Has(0x1000000)) {
        if (IsNegative(automaticDistance)) {
            near = isUpdated;
        } else {
            const vector3& there = actor->position;
            const vector3& here = position;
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

extern "C" void UpdateAutomaticPortal__7CPortalFf(CPortal* self, float) {
    CGame* game = _g_Game;
    CLevel* level = self->level;
    CAutomaticPortalState& state = self->automaticState;
    CActor* player = Player__6CLevelCFi(level, 0);
    float factor = state.state == CAutomaticPortalState::kClosed ? 1.0f : 1.1f;
    CActor* camera = Camera__6CLevelCFi(level, 0);
    bool near = false;
    if (camera && player && !player->IsDead() && self->ActorIsNear(player, factor))
        near = true;
    state.updates++;
    switch (state.state) {
    case CAutomaticPortalState::kClosed:
        if (self->isUpdated && lbl_802A630C && near) {
            if (!self->targetLevel.Length()) {
                CActor* target = FindTargetActor__7CPortalCFv(self);
                if (target) {
                    state.Set(CAutomaticPortalState::kOpen);
                    self->OpenAutomaticPortal(target);
                }
            } else {
                level->HandlePortalOpening(self, self->targetLevel.data);
                PushTargetLevel(self->targetLevel);
                state.Set(CAutomaticPortalState::kLoading);
            }
        }
        break;
    case CAutomaticPortalState::kLoading:
        if (self->isUpdated && near && lbl_802A630C) {
            const String& fileName = self->targetLevel;
            CLevel* targetLevel = FindLevelByFileName__5CGameCFPCc(game, fileName.data);
            if (targetLevel) {
                CActor* target = FindTargetActor__7CPortalCFv(self);
                if (target) {
                    state.Set(CAutomaticPortalState::kOpen);
                    SetUpdated__6CLevelFi(targetLevel, 0);
                    SetAllowsOthersToUpdate__6CLevelFi(level, 0);
                    targetLevel->SetIsPortalTarget(1);
                    self->OpenAutomaticPortal(target);
                }
            } else if (state.updates % 5 == 0 && !fn_800442D8(game)) {
                LogWarning__5CGameFPCce(_g_Game, lbl_80268EA8, fileName.data);
                PushTargetLevel(fileName);
            }
        } else {
            self->CloseAutomaticPortal();
            state.Set(CAutomaticPortalState::kClosed);
        }
        break;
    case CAutomaticPortalState::kOpen:
        if (self->isUpdated && near && lbl_802A630C) {
            if (self->IsAutomatic() && ActorIsCloseToCrossing__7CPortalCFRC6CActor(self, player, camera)) {
                AddCrossPortalActor__14CPortalManagerFP6CActor(level->portalManager, player);
                fn_800E6308(self, player, 0.0f);
                state.Set(CAutomaticPortalState::kCrossing);
            }
        } else {
            self->CloseAutomaticPortal();
            state.Set(CAutomaticPortalState::kClosed);
        }
        break;
    case CAutomaticPortalState::kCrossing:
        if (!self->isUpdated || !near || !lbl_802A630C) {
            if (player) {
                RemoveCrossPortalActor__14CPortalManagerFP6CActor(level->portalManager, player);
                SetRendered__6CActorFi(player, 1);
                fn_800E77EC(self, player);
            }
            self->CloseAutomaticPortal();
            state.Set(CAutomaticPortalState::kClosed);
        } else if (self->IsAutomatic()) {
            if (ActorIsCloseToCrossing__7CPortalCFRC6CActor(self, player, camera)) {
                AddCrossPortalActor__14CPortalManagerFP6CActor(level->portalManager, player);
            } else {
                RemoveCrossPortalActor__14CPortalManagerFP6CActor(level->portalManager, player);
                SetRendered__6CActorFi(player, 1);
                fn_800E77EC(self, player);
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
            SetAllowsOthersToUpdate__6CLevelFi(level, 0);
            SetUpdated__6CLevelFi(level, 0);
        }
        break;
    }
}

extern "C" void DoAutomaticManagementAfterActorMovedThroughPortal__7CPortalFP6CActor(CPortal* self, CActor* actor) {
    CGame* game = _g_Game;
    CLevel* level = self->level;
    CAutomaticPortalState& state = self->automaticState;
    switch (state.state) {
    case CAutomaticPortalState::kClosed:
    case CAutomaticPortalState::kLoading:
    case CAutomaticPortalState::kOpen:
        break;
    case CAutomaticPortalState::kCrossing:
        if (actor->IsKind(8)) {
            state.Set(CAutomaticPortalState::kCrossed);
            RemoveCrossPortalActor__14CPortalManagerFP6CActor(level->portalManager, actor);
            SetRendered__6CActorFi(actor, 1);
            if (self->targetLevel.Length()) {
                SetAllowsOthersToUpdate__6CLevelFi(level, 1);
                CLevel* target = FindLevelByFileName__5CGameCFPCc(game, self->targetLevel.data);
                if (target) {
                    CLevel_SetPendingReload(target, 0);
                    SetUpdated__6CLevelFi(target, 1);
                    SetAllowsOthersToUpdate__6CLevelFi(target, 0);
                }
            }
        }
        break;
    case CAutomaticPortalState::kCrossed:
        if (actor->IsKind(0x1000)) {
            state.Set(CAutomaticPortalState::kClosing);
            if (self->targetLevel.Length()) {
                CLevel_SetPendingReload(level, 0);
                CLevel* target = FindLevelByFileName__5CGameCFPCc(game, self->targetLevel.data);
                if (target)
                    CLevel_SetPendingReload(target, 1);
            }
            CActor* player = Player__6CLevelCFi(level, 0);
            if (player) {
                RemoveCrossPortalActor__14CPortalManagerFP6CActor(level->portalManager, player);
                SetRendered__6CActorFi(player, 1);
            }
            if (self->targetLevel.Length()) {
                CLevel* target = FindLevelByFileName__5CGameCFPCc(game, self->targetLevel.data);
                if (target) {
                    SetUpdated__6CLevelFi(target, 1);
                    CLevel_SetPendingReload(target, 1);
                    CLevelCreationInfo info;
                    info.fileName = level->name;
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
    self->through.Identity();
    self->throughBack.Identity();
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

extern "C" void Setup__7CPortalFv(CPortal* self) {
    self->XFOV *= 0.017453292f;
    self->YFOV *= 0.017453292f;
    Setup__6CActorFv(self);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
    if (self->automaticDistance != 0.0f) {
        const CBounds* bounds = Bounds__6CActorCFv(self);
        if (bounds) {
            const vector3& size = bounds->size;
            const vector3& scale = self->scale;
            self->automaticLow = scale.y * (bounds->center.y - size.y * 0.5f * 1.4f);
            self->automaticHigh = scale.y * (bounds->center.y + size.y * 0.5f * 1.4f);
        } else {
            LogWarning__5CGameFPCce(_g_Game, "Portal did not have necessary bounds information.");
        }
    }
}

extern "C" void fn_800E3468(CPortal* self, CActor* camera, unsigned char pass) {
    const vector3& scale = self->scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass <= 1 && (self->targets.size() || self->Mirror) && self->isOn) {
        matrix4 matrix = camera->Inverse();
        self->PreProcess(matrix, pass);
    }
}

extern "C" void fn_800E35E8(CPortal* self, CActor* camera, unsigned char pass) {
    const vector3& scale = self->scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass <= 1 && (self->targets.size() || self->Mirror) && self->isOn) {
        matrix4 matrix = camera->Inverse();
        self->V99(matrix, pass);
    }
}

extern "C" void fn_800E3768(CPortal* self, CCamera& camera, unsigned char pass) {
    const vector3& scale = self->scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass > 1)
        return;
    ActorPtr* i = self->targets.begin();
    while (i != self->targets.end()) {
        if (!i->target)
            i = actorVectorErase(&self->targets, i);
        else
            i++;
    }
    if ((self->targets.size() || self->Mirror || self->Snapshot == 1) && self->isOn)
        self->RenderPortal(camera);
}

extern "C" void BuildMirrorMatrix__FR7matrix4RC7vector3RC7vector3(matrix4& matrix, const vector3& point, const vector3& normal) {
    float distance = 2.0f * (point.x * normal.x + point.y * normal.y + point.z * normal.z);
    matrix.rows[0][0] = 1.0f - 2.0f * normal.x * normal.x;
    matrix.rows[1][0] = -2.0f * normal.x * normal.y;
    matrix.rows[2][0] = -2.0f * normal.x * normal.z;
    matrix.rows[3][0] = distance * normal.x;
    matrix.rows[0][1] = -2.0f * normal.y * normal.x;
    matrix.rows[1][1] = 1.0f - 2.0f * normal.y * normal.y;
    matrix.rows[2][1] = -2.0f * normal.y * normal.z;
    matrix.rows[3][1] = distance * normal.y;
    matrix.rows[0][2] = -2.0f * normal.z * normal.x;
    matrix.rows[1][2] = -2.0f * normal.z * normal.y;
    matrix.rows[2][2] = 1.0f - 2.0f * normal.z * normal.z;
    matrix.rows[3][2] = distance * normal.z;
    matrix.rows[0][3] = 0.0f;
    matrix.rows[1][3] = 0.0f;
    matrix.rows[2][3] = 0.0f;
    matrix.rows[3][3] = 1.0f;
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

extern "C" int fn_800E3998(const CPortal* self, const CActor* camera) {
    if (!self->isOn)
        return 0;
    if (!self->Snapshot && !self->Mirror && self->level->scene && self->level->scene->tree) {
        const CSceneTree* tree = self->level->scene->tree;
        void* planes = tree->owner->Find(tree->key)->planes;
        if (planes) {
            vector3 position;
            position = self->position;
            vector3 eye = camera->Position();
            const CPlane* plane = GetPlaneByName__16CSplittingPlanesCFPCc(planes, self->name);
            if (plane && DistanceToPlane(plane, eye) < 0.0f)
                return 0;
        }
    }
    return 1;
}

inline void CPortal::CalculateRotationThroughPortal() {
    CActor* target = Target();
    rotationThroughPortal = target->Angles().y + 3.1415927f - Angles().y;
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

extern "C" {
}

inline void matrix4::SetRotation(const radian3& angles) {
    float sx, cx, sy, cy, sz, cz;
    x_sincos__FfRfRf(angles.x, sx, cx);
    x_sincos__FfRfRf(angles.y, sy, cy);
    x_sincos__FfRfRf(angles.z, sz, cz);
    float sxsz = sx * sz;
    float sxcz = sx * cz;
    rows[0][0] = cy * cz + sy * sxsz;
    rows[0][1] = cx * sz;
    rows[0][2] = cy * sxsz - sy * cz;
    rows[1][0] = sy * sxcz - sz * cy;
    rows[1][1] = cx * cz;
    rows[1][2] = sy * sz + sxcz * cy;
    rows[2][0] = cx * sy;
    rows[2][1] = -sx;
    rows[2][2] = cx * cy;
    rows[0][3] = rows[1][3] = rows[2][3] = rows[3][0] = rows[3][1] = rows[3][2] = 0.0f;
    rows[3][3] = 1.0f;
}
inline void matrix4::Rotate(const radian3& angles) {
    matrix4 rotation;
    rotation.SetRotation(angles);
    *this = fn_802213BC(rotation, *this);
}
inline void matrix4::RotateX(float angle) {
    if (angle != 0.0f) {
        float sine, cosine;
        x_sincos__FfRfRf(angle, sine, cosine);
        matrix4 rotation;
        rotation.rows[0][1] = rotation.rows[0][2] = rotation.rows[0][3] = rotation.rows[1][0] = rotation.rows[1][3] = rotation.rows[2][0] = rotation.rows[2][3] = rotation.rows[3][0] = rotation.rows[3][1] = rotation.rows[3][2] = 0.0f;
        rotation.rows[0][0] = rotation.rows[3][3] = 1.0f;
        rotation.rows[1][1] = cosine;
        rotation.rows[2][1] = -sine;
        rotation.rows[1][2] = sine;
        rotation.rows[2][2] = cosine;
        *this = fn_802213BC(rotation, *this);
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
        return vector3(rows[0][0] * p.x + rows[1][0] * p.y + rows[2][0] * p.z + rows[3][0],
                       rows[0][1] * p.x + rows[1][1] * p.y + rows[2][1] * p.z + rows[3][1],
                       rows[0][2] * p.x + rows[1][2] * p.y + rows[2][2] * p.z + rows[3][2]);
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
struct CMaterial { int kind; };
struct CGeometry { int word0; CMaterial* material; };
extern "C" {
extern CFogManager* _g_pFogManager;
int CSnapshotEffect_InTextureRender();
void* GetMaterial__9CGeometryFv(CGeometry*);                                  // CGeometry::GetMaterial
CSnapshotTexture* GetTextureFromMaterial__16CMaterialManagerCFiii(CMaterialManager*, void* material, int, int);     // INFERRED: the texture of a material
void fn_801F467C(int* width, int* height);
int VRAM_GetRenderTargetBitmapFormat__Fv();
void SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(CSnapshotTexture*, int format, int width, int height);
void VRAM_RegisterRenderTarget__FR8x_bitmapi(CSnapshotTexture*, int);
CSnapshotEffect* Alloc__15CSnapshotEffectFP8x_bitmap(CSnapshotTexture*);                // CSnapshotEffect::Alloc
void Render__6CActorFv(CActor*);
void fn_800145E8(int);
void fn_8004C7D0(CLevel*, CCamera*);                            // INFERRED: CLevel::BeginRender
void EndRender__6CLevelFP7CCamera(CLevel*, CCamera*);                            // CLevel::EndRender
int ENG_GetBackfaceWinding__Fv();
void fn_800145D0(int);
void fn_80014570(int, int);
void GetRotations__6CActorCFP7radian3(const CActor*, radian3*);
}
inline radian3 operator-(const radian3& a, const radian3& b) { radian3 r; r = a; r.x -= b.x; r.y -= b.y; r.z -= b.z; return r; }
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline void Translate(matrix4& m, const vector3& v) { m.rows[3][0] += v.x; m.rows[3][1] += v.y; m.rows[3][2] += v.z; }
inline vector3 Translation(const matrix4& m) { return vector3(m.rows[3][0], m.rows[3][1], m.rows[3][2]); }
inline void PreTranslate(matrix4& m, const vector3& v) {
    m.rows[3][0] += m.rows[0][0] * v.x + m.rows[1][0] * v.y + m.rows[2][0] * v.z;
    m.rows[3][1] += m.rows[0][1] * v.x + m.rows[1][1] * v.y + m.rows[2][1] * v.z;
    m.rows[3][2] += m.rows[0][2] * v.x + m.rows[1][2] * v.y + m.rows[2][2] * v.z;
    m.rows[3][3] += m.rows[0][3] * v.x + m.rows[1][3] * v.y + m.rows[2][3] * v.z;
}

// INFERRED: the name. Reference parameters: the address of `portalPosition` is then a value that gcse shares with the first copy in Render.
static inline vector3 Difference(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
// INFERRED: the name. The position is written through a reference; a plain assignment gives other registers.
static inline void CopyPosition(const CActor& a, vector3& to) { to = a.position; }
// INFERRED: the name. The pointer is passed by reference: retail does not reuse the address of this first read for the later ones.
static inline vector3 PositionOf(const CActor* const& actor) { return actor->position; }
// Draws what is seen through the portal: into a texture (Snapshot), as a mirror, or from the target portal.
// NEAR MATCH: 1797 of 1797 instructions, 26 differ: the two address registers of one matrix copy are swapped.
extern "C" void Render__7CPortalFR7CCamera(CPortal* self, CCamera& camera) {
    void* targetPlanes = 0;
    CSceneRenderer* targetRenderer = 0;
    CSceneTree* tree = self->level->scene->tree;
    CSceneRenderer* renderer = tree->renderer;
    void* planes = tree->owner->Find(tree->key)->planes;
    if (self->targets.size()) {
        CLevel* level = __rf__17safe_ptrCFv(&self->targets.front())->level;
        CScene* scene = level ? level->scene : 0;
        if (scene) {
            CSceneTree* targetTree = scene->tree;
            targetRenderer = targetTree->renderer;
            targetPlanes = targetTree->owner->Find(targetTree->key)->planes;
        }
    }
    if (!planes && !targetPlanes && !self->Snapshot) {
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
    portalPosition = self->position;
    const CPlane* plane = 0;
    camera.Inverse();
    CView view = camera.view;
    CView savedView = view;
    CopyPosition(camera, savedPosition);
    matrix4 matrix;
    view.GetMatrix(&matrix);
    matrix4 savedMatrix = matrix;
    CGeometry* geometry = reinterpret_cast<CGeometry*>(self->geometry);
    if (self->Snapshot) {
        if (geometry) {
            if (!self->snapshot && self->targets.size()) {
                x_printf__FPCce("Portal: *****************************************************\n");
                if (CSnapshotEffect_InTextureRender() == 1 && geometry->material) {
                    CSnapshotTexture* texture = GetTextureFromMaterial__16CMaterialManagerCFiii(_g_pMaterialManager, GetMaterial__9CGeometryFv(geometry), 0, 0);
                    if (texture) {
                        self->XResolution = texture->Width();
                        self->YResolution = texture->Height();
                    } else {
                        x_printf__FPCce("Portal: Snapshot portal geometry has no texture\n");
                        return;
                    }
                    x_printf__FPCce("Portal: Snapshot portal will render to texture (%ix%i)\n", self->XResolution, self->YResolution);
                }
                fn_801F467C(&self->XResolution, &self->YResolution);
                self->snapshotTexture = new CSnapshotTexture;
                SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(self->snapshotTexture, VRAM_GetRenderTargetBitmapFormat__Fv(), self->XResolution, self->YResolution);
                x_printf__FPCce("Portal: Snapshot portal being created (%ix%i)\n", self->XResolution, self->YResolution);
                VRAM_RegisterRenderTarget__FR8x_bitmapi(self->snapshotTexture, 0);
                self->snapshot = Alloc__15CSnapshotEffectFP8x_bitmap(self->snapshotTexture);
                self->word656 = self->snapshot->Texture();
                self->snapshot->isPortal = 1;
                if (geometry) {
                    CMaterial* material = geometry->material;
                    if (material) {
                        if (CSnapshotEffect_InTextureRender() == 1) {
                            CSnapshotTexture* texture = GetTextureFromMaterial__16CMaterialManagerCFiii(_g_pMaterialManager, GetMaterial__9CGeometryFv(geometry), 0, 0);
                            self->snapshot->SetBaseTexture(texture);
                        }
                        if (material->kind == 2) {
                            self->word656 = self->snapshot->BlendedTexture();
                            ForceMaterial__9CGeometryFi(geometry, self->word656);
                        } else if (material->kind == 1) {
                            self->word656 = self->snapshot->Texture();
                            ForceMaterial__9CGeometryFi(geometry, self->word656);
                        }
                    }
                    x_printf__FPCce("Portal: *****************************************************\n");
                }
                if (_g_pMaterialManager)
                    CMaterialManager_DeferredPreRender(_g_pMaterialManager);
                Render__6CActorFv(self);
                if (_g_pMaterialManager)
                    _g_pMaterialManager->DeferredRender(1, 1);
            }
            self->snapshot->BeginSnapshot();
            if (self->targets.size()) {
                vector3 targetPosition = __rf__17safe_ptrCFv(&self->targets.front())->Position();
                radian3 angles;
                GetRotations__6CActorCFP7radian3(__rf__17safe_ptrCFv(&self->targets.front()), &angles);
                matrix4 targetMatrix;
                targetMatrix.Identity();
                targetMatrix.Rotate(angles);
                if (_g_pFogManager) {
                    _g_pFogManager->Update();
                    fn_800145E8(1);
                }
                CView snapshotView;
                CCamera* snapshotCamera = &self->snapshot->camera;
                snapshotCamera->Inverse();
                snapshotView = snapshotCamera->view;
                snapshotView.SetViewport(0, 0, self->snapshotTexture->Width(), self->snapshotTexture->Height());
                snapshotView.SetXFOV(self->XFOV);
                snapshotView.SetPixelSize(snapshotView.CalculatePixelSizeForYFOV(self->YFOV));
                snapshotView.SetMatrix(targetMatrix);
                snapshotCamera->view = snapshotView;
                SetPosition__6CActorFRC7vector3(snapshotCamera, targetPosition);
                CCamera* savedCamera = self->level->camera;
                self->level->camera = snapshotCamera;
                snapshotCamera->renderKind = 3;
                fn_8004C7D0(self->level, snapshotCamera);
                self->snapshot->BeginRender();
                EndRender__6CLevelFP7CCamera(self->level, snapshotCamera);
                snapshotCamera->renderKind = 0;
                if (_g_pFogManager)
                    fn_800145E8(0);
                self->level->camera = savedCamera;
                fn_8004C7D0(self->level, &camera);
            }
            if (_g_pFogManager) {
                _g_pFogManager->Update();
                fn_800145E8(1);
            }
            SetRendered__6CActorFi(self, 1);
            if (_g_pMaterialManager)
                CMaterialManager_DeferredPreRender(_g_pMaterialManager);
            self->snapshot->BeginGeometry();
            Render__6CActorFv(self);
            if (_g_pMaterialManager)
                _g_pMaterialManager->DeferredRender(1, 1);
            self->snapshot->EndGeometry();
            SetRendered__6CActorFi(self, 0);
            if (_g_pFogManager)
                fn_800145E8(0);
            self->snapshot->EndSnapshot();
        }
    } else if (self->Mirror) {
        vector3 normal;
        plane = GetPlaneByName__16CSplittingPlanesCFPCc(planes, self->name);
        if (plane) {
            renderer->DisablePlane(plane->word24, plane->word32);
            normal.x = plane->x;
            normal.y = plane->y;
            normal.z = plane->z;
        } else {
            x_printf__FPCce("PORTAL: Unable to find plane '%s'\n", self->name);
        }
        int winding = ENG_GetBackfaceWinding__Fv();
        if (winding == 1)
            fn_800145D0(2);
        else if (winding == 2)
            fn_800145D0(1);
        fn_80014570(ENG_GetBackfaceWinding__Fv(), 1);
        PsMatrix mirror;
        BuildMirrorMatrix__FR7matrix4RC7vector3RC7vector3(mirror, portalPosition, normal);
        vector3 mirrored;
        mirrored = mirror.Transform(position);
        Translate(matrix, savedPosition);
        matrix = Product(mirror, matrix);
        view.SetMatrix(matrix);
        view.SetMatrixLocked(1);
        camera.view = view;
        camera.renderKind = 2;
        CCamera* savedCamera = self->level->camera;
        self->level->camera = &camera;
        camera.SetPortalPosition(mirrored);
        fn_8004C7D0(self->level, &camera);
        self->level->Render(&camera);
        EndRender__6CLevelFP7CCamera(self->level, &camera);
        camera.renderKind = 0;
        camera.SetPortalPosition(vector3(0.0f, 0.0f, 0.0f));
        self->level->camera = savedCamera;
        savedView.SetMatrix(savedMatrix);
        camera.view = savedView;
        SetPosition__6CActorFRC7vector3(&camera, position);
        fn_8004C7D0(self->level, &camera);
        fn_800145D0(winding);
        fn_80014570(ENG_GetBackfaceWinding__Fv(), 1);
        if (plane)
            renderer->EnablePlane(plane->word24, plane->word32);
    } else {
        if (targetPlanes)
            plane = GetPlaneByName__16CSplittingPlanesCFPCc(targetPlanes, __rf__17safe_ptrCFv(&self->targets.front())->name);
        if (plane && targetRenderer)
            targetRenderer->DisablePlane(plane->word24, plane->word32);
        radian3 turn;
        vector3 newPosition;
        vector3 targetPosition = __rf__17safe_ptrCFv(&self->targets.front())->Position();
        radian3 angles;
        radian3 targetAngles;
        radian3 cameraAngles;
        GetRotations__6CActorCFP7radian3(__rf__17safe_ptrCFv(&self->targets.front()), &targetAngles);
        GetRotations__6CActorCFP7radian3(self, &angles);
        GetRotations__6CActorCFP7radian3(&camera, &cameraAngles);
        turn = targetAngles;
        turn.x -= angles.x;
        turn.y -= angles.y;
        turn.z -= angles.z;
        PsMatrix through;
        PsMatrix half;
        PsMatrix pitch;
        half.Identity();
        half.RotateY(3.1415927f);
        pitch.Identity();
        pitch.RotateX(cameraAngles.x);
        through.Identity();
        through.Rotate(turn);
        through *= half;
        PreTranslate(through, Difference(savedPosition, portalPosition));
        CopyPosition(camera, position);
        newPosition = targetPosition + Translation(through);
        matrix.Rotate(turn);
        matrix = Product(half, matrix);
        view.SetMatrix(matrix);
        camera.view = view;
        SetPosition__6CActorFRC7vector3(&camera, newPosition);
        CCamera* savedCamera = self->level->camera;
        self->level->camera = &camera;
        camera.renderKind = 1;
        camera.SetPortalPosition(newPosition);
        fn_8004C7D0(__rf__17safe_ptrCFv(&self->targets.front())->level, &camera);
        __rf__17safe_ptrCFv(&self->targets.front())->level->Render(&camera);
        EndRender__6CLevelFP7CCamera(__rf__17safe_ptrCFv(&self->targets.front())->level, &camera);
        self->RigForCrossPortalActors();
        RenderCrossPortalActors__14CPortalManagerFv(self->manager);
        self->UnRigForCrossPortalActors();
        camera.renderKind = 0;
        camera.SetPortalPosition(vector3(0.0f, 0.0f, 0.0f));
        self->level->camera = savedCamera;
        savedView.SetMatrix(savedMatrix);
        camera.view = savedView;
        SetPosition__6CActorFRC7vector3(&camera, position);
        fn_8004C7D0(__rf__17safe_ptrCFv(&self->targets.front())->level, &camera);
        fn_8004C7D0(self->level, &camera);
    }
    if (plane && targetRenderer)
        targetRenderer->EnablePlane(plane->word24, plane->word32);
}

extern "C" {
// CPortal::BuildThroughMatrices: the matrices that take a point through the portal and back.
extern "C" void BuildThroughMatrices__7CPortalFv(CPortal* self) {
    CActor* target = self->Target();
    matrix4 turn;
    turn.Identity();
    turn.RotateY(3.1415927f);
    self->through.Identity();
    vector3 scale = self->scale;
    vector3 targetScale = target->scale;
    SetScale__6CActorFfff(self, 1.0f, 1.0f, 1.0f);
    SetScale__6CActorFfff(target, 1.0f, 1.0f, 1.0f);
    const matrix4& targetMatrix = target->Inverse();
    self->through *= targetMatrix;
    self->through *= turn;
    self->through *= self->Matrix392();
    self->throughBack.Identity();
    self->throughBack = self->through;
    self->throughBack.Invert();
    SetScale__6CActorFRC7vector3(self, scale);
    SetScale__6CActorFRC7vector3(target, targetScale);
}

int InFrontOfPortal__7CPortalFRC7vector3f(const CPortal* self, const vector3& point, float distance) {
    vector3 origin(0.0f, 0.0f, 0.0f);
    if (distance != 0.0f)
        origin += BackwardInWorld__6CActorCFv(self) * distance;
    const vector3& position = self->position;
    origin += position;
    vector3 offset;
    offset = point;
    offset -= origin;
    return DotProduct(ForwardInWorld__6CActorCFv(self), offset) < 0.0f;
}

void fn_800E6308(CPortal* self, CActor* actor, float distance) {
    if (self->targets.size()) {
        CNearbyActorInfo* info = fn_80243AEC(&self->nearbyActors, actor);
        info->distance = distance;
        info->isInFront = InFrontOfPortal__7CPortalFRC7vector3f(self, actor->position, distance);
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
        info->isInFront = InFrontOfPortal__7CPortalFRC7vector3f(self, actor->position, info->distance);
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
    return vector3(m.rows[0][0] * v.x + m.rows[1][0] * v.y + m.rows[2][0] * v.z + m.rows[3][0],
                  m.rows[0][1] * v.x + m.rows[1][1] * v.y + m.rows[2][1] * v.z + m.rows[3][1],
                  m.rows[0][2] * v.x + m.rows[1][2] * v.y + m.rows[2][2] * v.z + m.rows[3][2]);
}
// The dynamic cast of the game.
inline bool IsType(const CTypeInfo* wanted, const CTypeInfo* type) {
    bool is = false;
    if (wanted == type || (type && IsInHierarchy(wanted, type->parent)))
        is = true;
    return is;
}
inline CPortal* CastToPortal(CActor* actor) {
    CPortal* portal;
    if (!IsType(&lbl_802A6310, actor->TypeInfo()))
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
            RemoveCrossPortalActor__14CPortalManagerFP6CActor(self->level->portalManager, actor);
            RemoveActor__6CLevelFP6CActor(self->level, actor);
            AddActor__6CLevelFP6CActorP6CActor(self->Target()->level, actor, 0);
        }
        vector3 position;
        position = actor->position;
        position = actor->position * self->through;
        SetPosition__6CActorFRC7vector3(actor, position);
        radian3 rotation = actor->Angles();
        rotation.y += self->rotationThroughPortal;
        SetRotations__6CActorFRC7radian3(actor, rotation);
        vector3 velocity;
        velocity = actor->Velocity();
        RotateY(velocity, self->rotationThroughPortal);
        actor->SetVelocity(velocity);
        vector3 direction;
        direction = actor->vector284;
        RotateY(direction, self->rotationThroughPortal);
        actor->SetVector284(direction);
        if (ToPortal(self->targets.front()))
            ReceiveActor__7CPortalFP6CActorRC7CPortal(ToPortal(self->targets.front()), actor, *self);
        actor->HandlePortalCrossed(self, target);
        CCamera* camera = static_cast<CCamera*>(Camera__6CLevelCFi(self->level, 0));
        if (!camera)
            camera = static_cast<CCamera*>(Camera__6CLevelCFi(self->Target()->level, 0));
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
        if (actor->IsKind(8)) {
            here |= 8;
            there |= 1;
        }
        if (actor->IsKind(0x1000)) {
            here |= 16;
            there |= 2;
        }
        if (!Player__6CLevelCFi(self->level, 0) && !Camera__6CLevelCFi(self->level, 0)) {
            here |= 32;
            there |= 4;
        }
        if (here)
            TriggerLinks__6CLevelFsP6CActorPCv(self->level, 28, actor, here);
        if (there)
            TriggerLinks__6CLevelFsP6CActorPCv(self->Target()->level, 28, actor, there);
    }
}

// A portal to draw: its depth as the key, and its place in the list of portals.
struct SortObject {
    int key;
    int portal;
};

extern "C" { void sortReserve(Vector<SortObject>*, int); void sortPushBack(Vector<SortObject>*, const SortObject&); void sortClear(Vector<SortObject>*); }
extern "C" void fn_800E6FFC(CPortalManagerHelper*, Vector<SortObject>& objects);

// CPortalManagerHelper::Render: draws the portals from the farthest to the nearest.
extern "C" int fn_800E6AD8(CPortalManagerHelper* self, CCamera& camera) {
    if (self->portals->size() == 0)
        return 1;
    camera.Inverse();
    CView view = camera.view;
    Vector<SortObject> objects = Allocator();
    sortReserve(&objects, self->portals->last - self->portals->first);
    int i;
    for (i = 0; i < self->portals->size(); i++) {
        PsMatrix matrix;
        vector3 position;
        matrix = Product(camera.Inverse(), (*self->portals)[i]->Inverse());
        position = matrix.Transform((*self->portals)[i]->position);
        SortObject object;
        object.portal = i;
        object.key = (int)(position.z * 10000.0f + 10000000.0f);
        sortPushBack(&objects, object);
    }
    fn_800E6FFC(self, objects);
    lbl_802A6308++;
    for (i = 0; i < objects.size(); i++)
        (*self->portals)[objects[i].portal]->RenderPass(camera, lbl_802A6308);
    lbl_802A6308--;
    sortClear(&objects);
    return 0;
}

// Sorts by the low 24 bits of the key, two bits at a time.
extern "C" void fn_800E6FFC(CPortalManagerHelper*, Vector<SortObject>& objects) {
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

//@NEXT
extern "C" {
//@TAIL
extern const CProperty lbl_80269100[] = {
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

#pragma implementation
#pragma interface
inline const CTypeInfo* fn_800E718C() { return &lbl_802A6310; }

}

inline CPortal::CPortal(const char* type, const char* name, const char* values, CPortalManager* newManager)
    : CActor(type, name, values), Mirror(0), Snapshot(0), float628(90.0f), targets(Allocator()), snapshot(0), snapshotTexture(0), word656(0), manager(newManager) {
    Initialize__7CPortalFv(this);
}
extern "C" {
inline void Update__7CPortalFf(CPortal* self, float seconds) {
    infoListReduce(&self->nearbyActors);
    UpdateNearbyActors__7CPortalFf(self, seconds);
    Update__6CActorFf(self, seconds);
    if (self->automaticDistance != 0.0f)
        UpdateAutomaticPortal__7CPortalFf(self, seconds);
    SetRendered__6CActorFi(self, 0);
}

inline void fn_800E72B8(int value) { lbl_802A630C = value; }

inline void fn_800E72C4(CPortal* self) {
    if (Player__6CLevelCFi(self->level, 0))
        TurnOff__6CActorFv(self);
}

inline void HandleFingeredActor__7CPortalFP6CActor(CPortal* self, CActor* actor) {
    if (actor == self) {
        clearTargets(&self->targets);
        fn_80244584(&self->nearbyActors);
    } else if (actor) {
        self->SetTarget(actor);
        BuildThroughMatrices__7CPortalFv(self);
        CalculateRotationThroughPortal__7CPortalFv(self);
    }
}

inline void fn_800E73A4(CPortal*) {}
inline void fn_800E73A8(CPortal*) {}
inline void fn_800E73AC(CPortal*, CCamera&, unsigned char) {}
inline void fn_800E73B0(CPortal*, unsigned char) {}
inline void fn_800E73B4(CPortal*, unsigned char) {}

inline void fn_800E73B8(CPortal* self, CCamera& camera, unsigned char pass) {
    const vector3& scale = self->scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass <= 1 && (self->targets.size() || self->Mirror) && self->isOn)
        self->V100(camera, pass);
}

inline void fn_800E7464(CPortal* self, CCamera*, unsigned char pass) {
    const vector3& scale = self->scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass <= 1 && (self->targets.size() || self->Mirror) && self->isOn)
        self->PostProcess(pass);
}

inline void fn_800E7514(CPortal* self, CCamera*, unsigned char pass) {
    const vector3& scale = self->scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass <= 1 && (self->targets.size() || self->Mirror) && self->isOn)
        self->V103(pass);
}

inline int fn_800E75C4(CPortal* self) {
    if (self->targets.size() && ((self->targets.front().Exists() && self->Target() != self) || self->Snapshot || self->Mirror) && self->isOn)
        return 1;
    return 0;
}

inline int fn_800E7664(const CPortal* self) { return self->Snapshot; }
inline void PostProcess__7CPortalFUc(CPortal*) {}
inline void RigForCrossPortalActors__7CPortalFv(CPortal*) {}

inline int CPortal_ParseProperty(CPortal* self, CTextFileParser* parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80269100)) {
        found = 1;
        if (parser->Is("po_l"))
            ChangeToDataFileName__5CGameCFRQ25x_std6string(_g_Game, self->targetLevel);
    } else if (ParseProperty__6CActorFR15CTextFileParser(self, parser)) {
        found = 1;
    }
    return found;
}

inline void CalculateRotationThroughPortal__7CPortalFv(CPortal* self) {
    self->CalculateRotationThroughPortal();
}

inline void fn_800E77EC(CPortal* self, CActor* actor) { fn_80243C80(&self->nearbyActors, actor); }

inline void ReceiveActor__7CPortalFP6CActorRC7CPortal(CPortal*, CActor*, const CPortal&) {}

inline int InterLevelPortal__7CPortalCFv(const CPortal* self) {
    int different = 0;
    if (self->Target()) {
        const CLevel* level = self->level;
        if (level != self->Target()->level)
            different = 1;
    }
    return different;
}

}

inline CPortalManager::CPortalManager(CLevel* newLevel) : crossActors(Allocator()) {
    setupManager(this);
    level = newLevel;
    x_printf__FPCce("PORTAL: Creating GameCube Portal Manager\n");
    helper = __ct__23CPS2PortalManagerHelperFP14CPortalManagerP6CLevel(__nw__19CGameClassAllocatorUi(144), this, newLevel);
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

inline int fn_800E7994(CPortalManager* self, CCamera& camera) {
    ActorPtr* actor = self->crossActors.begin();
    while (actor != self->crossActors.end()) {
        if (!actor->target) {
            actor = actorVectorErase(&self->crossActors, actor);
        } else {
            SetRendered__6CActorFi(__rf__17safe_ptrCFv(actor++), 0);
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

inline void fn_800E7A5C(CPortalManager*) {}

inline int fn_800E7A60(CPortalManager* self) {
    int result = 0;
    if (self->helper)
        result = self->helper->PreRenderEnd();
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

inline unsigned char GetWorldDepth__14CPortalManagerFv() { return lbl_802A6308; }
inline void IncrementWorldDepth__14CPortalManagerFv() { lbl_802A6308++; }
inline void DecrementWorldDepth__14CPortalManagerFv() { lbl_802A6308--; }

inline CPortal* CreatePortalActor__14CPortalManagerFPCcPCcPCc(CPortalManager* self, const char* type, const char* name, const char* values) {
    return self->helper ? self->helper->CreatePortalActor(type, name, values) : 0;
}

inline void AddCrossPortalActor__14CPortalManagerFP6CActor(CPortalManager* self, CActor* actor) {
    if (actor && fn_8023F010(self->crossActors.begin(), self->crossActors.end(), actor) == self->crossActors.end())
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
        fn_802442F8(&self->crossActors);
}

inline void RenderCrossPortalActors__14CPortalManagerFv(CPortalManager* self) {
    CMaterialManager_DeferredPreRender(_g_pMaterialManager);
    for (ActorPtr* i = self->crossActors.begin(); i != self->crossActors.end(); i++) {
        CActor* actor = *i;
        if (actor) {
            SetRendered__6CActorFi(actor, 1);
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
        fn_800E7F50(this, (*portals)[portals->size() - 1]);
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

inline int fn_800E7F50(CPortalManagerHelper* self, CPortal* portal) {
    CPortal** found = portalFind(self->portals->begin(), self->portals->end(), portal);
    Vector<CPortal*>& portals = *self->portals;
    if (found == portals.end())
        return 0;
    fn_80244704(&portals, found);
    return 1;
}

inline int fn_800E7FB4(CPortalManagerHelper*) { return 0; }
inline int fn_800E7FBC(CPortalManagerHelper*) { return 0; }
inline int fn_800E7FC4(CPortalManagerHelper*) { return 0; }

inline CPortal* fn_800E7FCC(CPortalManagerHelper* self, const char* type, const char* name, const char* values) {
    return new CPortal(type, name, values, self->manager);
}

}

inline CAutomaticPortalState::CAutomaticPortalState() : state(0), updates(0) {}
