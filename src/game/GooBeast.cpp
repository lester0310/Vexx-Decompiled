// Vexx (GJXP51) - Goo beasts: the base class with the head that follows the player, the big one, and the small one that comes out of it
// Range: 0x801D35AC - 0x801D4A14 (5224 bytes, 25 functions). INFERRED: the file name, from the classes.
// Built with -mps-float. Owns .rodata 0x80284B28-0x80284D28 and .data 0x802A7DC8-0x802A7DD0, so the constants must stay literals.
#include "game/paired_matrix.hpp"

#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80284B28[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80284B54[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80284B70[] = "Filename not saved in release builds.";
extern const char lbl_80284B98[] = "";

extern "C" {
extern const void* const __vt__13CBaseGooBeast[];  // the method table of CBaseGooBeast
extern const CActorModeInfo m_ModeTable__13CBaseGooBeast[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
extern const void* const __vt__9CGooBeast[];  // the method table of CGooBeast
extern const void* const __vt__13CMiniGooBeast[];  // the method table of CMiniGooBeast
extern const CActorModeInfo m_ModeTable__9CGooBeast[];
extern const CActorModeInfo m_ModeTable__13CMiniGooBeast[];
extern int m_AllCreaturesAreBrainDead__9CCreature;
matrix4 multiply(const matrix4&, const matrix4&) __asm__("fn_802213BC");
matrix4& multiplyBy(matrix4*, const matrix4&) __asm__("__ml__FRC7matrix4RC7matrix4");
void InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(CActor*, int bone, const matrix4* (*function)(const matrix4*, const matrix4*, const vector3&, int, void*), void* context, int);
void ActivateOverrideBone__6CActorCFi(CActor*, int bone);  // starts the function of the bone. INFERRED
void SetTrackingId__6CActorFPCv(CActor*, int);
void sym_CJinxedLevel_DecreaseSpawnedGooBeastCount(CLevel*);
void sym_CJinxedLevel_IncreaseSpawnedGooBeastCount(CLevel*);
int sym_CJinxedLevel_NumberOfSpawnedGooBeasts(CLevel*);
void __dt__9CCreatureFv(CCreature* self);
}

extern "C" const CActorModeInfoList m_ModeHierarchy__13CBaseGooBeast = {m_ModeTable__13CBaseGooBeast, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__13CBaseGooBeast[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

static inline matrix4 operator*(const matrix4& a, const matrix4& b) { return multiply(a, b); }
static inline void RotateY(matrix4& matrix, float angle) {
    matrix4 T;
    float S, C;
    if (angle == 0.0f)
        return;
    x_sincos__FfRfRf(angle, S, C);
    T.Identity();
    T.M[0][0] = C;
    T.M[2][0] = S;
    T.M[0][2] = -S;
    T.M[2][2] = C;
    matrix = multiply(T, matrix);
}
static inline void PreRotateX(matrix4& matrix, float angle) {
    matrix4 T;
    float S, C;
    if (angle == 0.0f)
        return;
    x_sincos__FfRfRf(angle, S, C);
    T.Identity();
    T.M[1][1] = C;
    T.M[2][1] = -S;
    T.M[1][2] = S;
    T.M[2][2] = C;
    multiplyBy(&matrix, T);
}

// 0x801D35AC (2440 bytes): the function of the head bone turns it to the player
const matrix4* CBaseGooBeast::HeadTrackCallBack(const matrix4* m1, const matrix4* m2, const vector3& unused, int bone, void* actor) {
    CBaseGooBeast* self = static_cast<CBaseGooBeast*>(static_cast<CActor*>(actor));
    if (!Player(self))
        return m2;

    matrix4 world = self->m_objectToWorld;
    world = world * *m1;
    world.AddTranslate(self->m_objectToWorld.TransformNoTranslate(vector3(0.0f, self->m_height, 0.0f)));
    vector3 position = world.GetTranslation();
    CLook& look = self->m_look;

    matrix4 parent;
    self->m_geometry->GetBindMatrix(bone - 1, parent);
    parent.ClearTranslation();
    parent.InvertSRT();
    world.ClearTranslation();
    world = world * parent;

    vector3 target = Player(self)->Position();
    target -= position;

    vector3 forward(0.0f, 0.0f, -1.0f);
    forward = world * forward;

    float pitch = -Pitch(forward);
    float yaw = Heading(forward) + 3.1415927f;
    float targetPitch = -Pitch(target);
    float targetYaw = Heading(target) + 3.1415927f;

    yaw = Clamp(x_ModAngle2__Ff(targetYaw - yaw), look.m_lowest.m_yaw, look.m_highest.m_yaw);
    pitch = Clamp(x_ModAngle2__Ff(targetPitch - pitch), look.m_lowest.m_pitch, look.m_highest.m_pitch);

    const float turnRate = 0.1f;
    look.m_current.m_pitch += turnRate * x_MinAngleDiff__Fff(pitch, look.m_current.m_pitch);
    look.m_current.m_yaw += turnRate * x_MinAngleDiff__Fff(yaw, look.m_current.m_yaw);

    matrix4 local;
    self->m_geometry->GetBindMatrix(bone, local);
    local.ClearTranslation();
    self->m_headMatrix = parent;
    self->m_headMatrix = self->m_headMatrix * local;
    RotateY(self->m_headMatrix, -look.m_current.m_pitch);
    PreRotateX(self->m_headMatrix, -look.m_current.m_yaw);
    return &self->m_headMatrix;
}

extern "C" const CActorModeInfoList m_ModeHierarchy__9CGooBeast = {m_ModeTable__9CGooBeast, &m_ModeHierarchy__13CBaseGooBeast};

extern "C" const CActorModeInfo m_ModeTable__9CGooBeast[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// INFERRED: the name. The original tools aligned each data section to 8 bytes, ours only to 4; the attribute puts the pointer at the retail
// address. A port can drop it.
static const char* SPAWN_MINI_GOOBEAST_CAUSE __attribute__((aligned(8))) = "SpawnMiniGooBeast";

// 0x801D3F34 (392 bytes): when it dies, two small ones come out of it, but only one when there are many in the level
void CGooBeast::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    CCreature::HandleAttackFromPlayer(player, attack, damage);
    if (HealthOf(this) - damage <= 0.0f) {
        CLevel* level = m_level;
        if (sym_CJinxedLevel_NumberOfSpawnedGooBeasts(level) <= 4) {
            if (m_spawnId == -1) {
                SetTrackingId__6CActorFPCv(this, -1);
                HandleCause(6, this, SPAWN_MINI_GOOBEAST_CAUSE);
                HandleCause(6, this, SPAWN_MINI_GOOBEAST_CAUSE);
            } else {
                SetTrackingId__6CActorFPCv(this, -2);
                HandleCause(6, this, SPAWN_MINI_GOOBEAST_CAUSE);
                SetTrackingId__6CActorFPCv(this, -1);
                HandleCause(6, this, SPAWN_MINI_GOOBEAST_CAUSE);
            }
            SetTrackingId__6CActorFPCv(this, m_spawnId);
            sym_CJinxedLevel_IncreaseSpawnedGooBeastCount(level);
        } else {
            HandleCause(6, this, SPAWN_MINI_GOOBEAST_CAUSE);
        }
    }
}

extern "C" const CActorModeInfoList m_ModeHierarchy__13CMiniGooBeast = {m_ModeTable__13CMiniGooBeast, &m_ModeHierarchy__13CBaseGooBeast};

extern "C" const CActorModeInfo m_ModeTable__13CMiniGooBeast[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// 0x801D40BC (316 bytes): the small one lives for a limited time; then a big one takes its place
void CMiniGooBeast::Update(float time) {
    static const char* SPAWN_GOOBEAST_CAUSE = "SpawnGooBeast";
    if (!fn_801CD7E8())
        return;
    if (Player(this)) {
        ActivateOverrideBone__6CActorCFi(this, 9);
        if (m_AllCreaturesAreBrainDead__9CCreature) {
            CActor::Update(time);
        } else {
            MoveTowardsTarget(time);
            TurnTowardsTarget(time);
            CCreature::Update(time);
        }
    }
    m_lifeTime -= time;
    if (m_lifeTime <= 0.0f && ModeId() != 16) {
        SetTrackingId__6CActorFPCv(this, m_spawnId);
        HandleCause(6, this, SPAWN_GOOBEAST_CAUSE);
        End();
    }
}

extern "C" const CProperty MemberProperties__13CMiniGooBeast[] = {
    {"mgbrt", 13, 1512, 0},
    {0, 0, 0, 0},
};

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80284C80[] = "Blocking on an async load for CRC=%x.\n";
// The constants of the constructors of CBaseGooBeast and CGooBeast, whose separate copies the original linker removed
extern const float lbl_80284CA8[] = {-0.87266463f, -1.0471976f, 0.0f, 0.87266463f, 1.0471976f, -1.0f};
extern const float lbl_80284CC0[] = {-0.87266463f, -1.0471976f, 0.0f, 0.87266463f, 1.0471976f, -1.0f};

// 0x801D41F8 (12 bytes)
const CActorModeInfo* CBaseGooBeast::ModeTable() const {
    return m_ModeTable__13CBaseGooBeast;
}

// 0x801D4204 (12 bytes)
const CActorModeInfoList* CBaseGooBeast::ModeHierarchy() const {
    return &m_ModeHierarchy__13CBaseGooBeast;
}

// 0x801D4210 (48 bytes): the destructor
extern "C" void __dt__13CBaseGooBeastFv(CBaseGooBeast* self) {
    SetMethodTable(self, __vt__13CBaseGooBeast);
    __dt__9CCreatureFv(self);
}

static inline int LacksTracking(const CActor* actor) { return actor->m_specialties.Get() == 0; }
static inline int TrackingId(const CActor* actor) { return LacksTracking(actor) ? 0 : reinterpret_cast<int>(actor->m_specialties->m_trackingId); }

// One that came out of another does not come back after its death.
static inline void PrepareGooBeast(CBaseGooBeast* self) {
    self->CCreature::Setup();
    if (TrackingId(self) == -1) {
        self->m_spawnId = -1;
        self->SetNumberOfReincarnationsLeft(0);
    } else if (TrackingId(self) == -2) {
        self->m_spawnId = -2;
        self->SetNumberOfReincarnationsLeft(0);
    }
    SetTrackingId__6CActorFPCv(self, self->m_spawnId);
}

// 0x801D4240 (148 bytes)
void CBaseGooBeast::Setup() {
    PrepareGooBeast(this);
}

// 0x801D42D4 (168 bytes)
void CBaseGooBeast::Update(float time) {
    if (!Player(this))
        return;
    ActivateOverrideBone__6CActorCFi(this, 9);
    if (m_AllCreaturesAreBrainDead__9CCreature) {
        CActor::Update(time);
    } else {
        MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

// 0x801D437C (96 bytes)
void CBaseGooBeast::HandleAllResourcesLoaded(CGeometry* geometry) {
    CCreature::HandleAllResourcesLoaded(geometry);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 9, HeadTrackCallBack, this, 0);
    DoPatrol();
}

// 0x801D43DC (68 bytes)
void CBaseGooBeast::AdvanceDieMode(float) {
    if (m_animationHasEnded)
        End();
}

// 0x801D4420 (12 bytes)
const CActorModeInfo* CGooBeast::ModeTable() const {
    return m_ModeTable__9CGooBeast;
}

// 0x801D442C (12 bytes)
const CActorModeInfoList* CGooBeast::ModeHierarchy() const {
    return &m_ModeHierarchy__9CGooBeast;
}

// 0x801D4438 (48 bytes): the destructor. Only the table of the base class is left
extern "C" void __dt__9CGooBeastFv(CGooBeast* self) {
    SetMethodTable(self, __vt__13CBaseGooBeast);
    __dt__9CCreatureFv(self);
}

inline CBaseGooBeast::CBaseGooBeast(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {
    m_look.m_lowest.Set(-0.87266463f, -1.0471976f, 0.0f);
    m_look.m_highest.Set(0.87266463f, 1.0471976f, 0.0f);
    m_look.m_current.Set(0.0f, 0.0f, 0.0f);
    m_spawnId = -3;
    unknown1192 = -1.0f;
    unknown944 = 1;
    unknown945 = 0;
}
inline CGooBeast::CGooBeast(const char* name, const char* className, const char* geometryFileName) : CBaseGooBeast(name, className, geometryFileName) {}
inline CMiniGooBeast::CMiniGooBeast(const char* name, const char* className, const char* geometryFileName) : CBaseGooBeast(name, className, geometryFileName) { m_lifeTime = 0.0f; }

// 0x801D4468 (228 bytes)
CActor* CGooBeast::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CGooBeast(name, className, geometryFileName);
}

// 0x801D454C (180 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CGooBeast::Update(float time) {
    if (!fn_801CD7E8() || !Player(this))
        return;
    ActivateOverrideBone__6CActorCFi(this, 9);
    if (m_AllCreaturesAreBrainDead__9CCreature) {
        CActor::Update(time);
    } else {
        MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

// 0x801D4600 (84 bytes)
void CGooBeast::CopyStateFrom(const CCreature& other) {
    CCreature::CopyStateFrom(other);
    m_spawnId = static_cast<const CGooBeast&>(other).m_spawnId;
    bool copied = m_spawnId == -1;
    if (copied || m_spawnId == -2)
        SetNumberOfReincarnationsLeft(0);
}

// 0x801D4654 (12 bytes)
const CActorModeInfo* CMiniGooBeast::ModeTable() const {
    return m_ModeTable__13CMiniGooBeast;
}

// 0x801D4660 (12 bytes)
const CActorModeInfoList* CMiniGooBeast::ModeHierarchy() const {
    return &m_ModeHierarchy__13CMiniGooBeast;
}

extern const float lbl_80284CF0[] = {-0.87266463f, -1.0471976f, 0.0f, 0.87266463f, 1.0471976f, -1.0f};  // of the constructor, as above

// 0x801D466C (48 bytes): the destructor. Only the table of the base class is left
extern "C" void __dt__13CMiniGooBeastFv(CMiniGooBeast* self) {
    SetMethodTable(self, __vt__13CBaseGooBeast);
    __dt__9CCreatureFv(self);
}

// 0x801D469C (232 bytes)
CActor* CMiniGooBeast::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CMiniGooBeast(name, className, geometryFileName);
}

// 0x801D4784 (160 bytes)
void CMiniGooBeast::Setup() {
    PrepareGooBeast(this);
    SetNumberOfReincarnationsLeft(0);
}

// 0x801D4824 (104 bytes)
int CMiniGooBeast::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__13CMiniGooBeast) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D488C (140 bytes)
void CMiniGooBeast::HandleCollisionWithPlayer(CActor&, const CCollision&) {
    if (ModeTime() > 0.1f) {
        m_isDying = 1;
        SetHealth__6CActorFfii(this, 1, 1, 0.0f);
        DoDie();
    }
}

// 0x801D4918 (184 bytes)
void CMiniGooBeast::HandleSpawnedActor(CActor& spawned) {
    ChangeAngles(&spawned).y = m_rotation.Angles().y;
}

// 0x801D49D0 (68 bytes)
void CMiniGooBeast::EnterDieMode() {
    if (m_spawnId == -1)
        sym_CJinxedLevel_DecreaseSpawnedGooBeastCount(m_level);
    CCreature::EnterDieMode();
}
