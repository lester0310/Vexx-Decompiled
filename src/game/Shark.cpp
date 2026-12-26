// Vexx (GJXP51) - Shark: swims, and turns its head to its target
// Range: 0x801DD5FC - 0x801DE720 (4388 bytes, 17 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80285BAC-0x80285CF8, so the constants must stay literals.
#include "game/paired_matrix.hpp"

// The compiler makes the method table here. The build compares it with retail and links the retail one (link order).
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80285BAC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80285BD8[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80285BF4[] = "Filename not saved in release builds.";
extern const char lbl_80285C1C[] = "";

extern "C" {
extern const CActorModeInfo m_ModeTable__6CShark[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
extern const float lbl_802831A4;  // 0.5
matrix4 multiply(const matrix4&, const matrix4&) __asm__("fn_802213BC");
matrix4& multiplyBy(matrix4*, const matrix4&) __asm__("__ml__FRC7matrix4RC7matrix4");
int sym_CGeneralAi_CTarget_operator(const CGeneralAi::CTarget*);
void InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(CActor*, int bone, const matrix4* (*function)(const matrix4*, const matrix4*, const vector3&, int, void*), void* context, int);
void ActivateOverrideBone__6CActorCFi(CActor*, int bone);  // starts the function of the bone. INFERRED
}

extern "C" const CActorModeInfoList m_ModeHierarchy__6CShark = {m_ModeTable__6CShark, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__6CShark[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// The original linker removed the separate copy of the constructor, but kept its constants (0x80285CCC). The game runs the copy that is expanded in Make.
inline STRIPPED_BY_LINKER CShark::CShark(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {
    CLookAngles lowest(-0.17453292f, -0.61086524f, 0.0f);
    CLookAngles highest(0.17453292f, 0.61086524f, 0.0f);
    m_look.m_lowest = lowest;
    m_look.m_highest = highest;
    m_look.m_current.Set(0.0f, 0.0f, 0.0f);
    unknown1192 = -1.0f;
    unknown944 = 1;
}

// 0x801DD5FC (248 bytes)
CActor* CShark::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CShark(name, className, geometryFileName);
}

extern "C" const CProperty MemberProperties__6CShark[] = {
    {0, 0, 0, 0},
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
static inline void PreRotateZ(matrix4& matrix, float angle) {
    matrix4 T;
    float S, C;
    if (angle == 0.0f)
        return;
    x_sincos__FfRfRf(angle, S, C);
    T.Identity();
    T.M[0][0] = C;
    T.M[1][0] = -S;
    T.M[0][1] = S;
    T.M[1][1] = C;
    multiplyBy(&matrix, T);
}

// 0x801DD6F4 (2436 bytes): the function of the head bone turns it to the target
const matrix4* CShark::HeadTrackCallBack(const matrix4* m1, const matrix4* m2, const vector3& unused, int bone, void* actor) {
    CShark* self = static_cast<CShark*>(static_cast<CActor*>(actor));
    if (!sym_CGeneralAi_CTarget_operator(&self->m_moveTarget))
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

    vector3 target = self->m_moveTarget.Position();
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
    PreRotateZ(self->m_headMatrix, -look.m_current.m_yaw);
    return &self->m_headMatrix;
}

// 0x801DE078 (372 bytes)
void CShark::EnterRecoverMode() {
    ResetTargets();
    StartCountdown(m_times.m_recover.Pick());
    m_increaseScale = 1.0f;
    vector3 ahead = ForwardInWorld();
    NormalizeFlat(ahead);
    ahead *= 15.0f;
    AimAt(this, ahead);
}

static inline bool IsOutsideItsPatrolRange(const CCreature* creature) {
    bool isOutside = false;
    if (creature->m_leash.m_patrolDistance > 0.0f && creature->IsOutsidePatrolRange(creature->Position()))
        isOutside = true;
    return isOutside;
}

// 0x801DE1EC (416 bytes)
void CShark::AdvancePatrolMode(float) {
    if (m_enemy.Actor() && !IgnoreThisTarget(*Player(this)) && HitStunLeft(Player(this)) < 0.0001f)
        EnterAlertOrNextBestMode();
    else if (IsOutsideItsPatrolRange(this) && IsOutsidePatrolRange(m_moveTarget.Position()))
        SetMode(15);
    else if (m_countdown.m_hasExpired) {
        SetMode(0);
        EnterPatrolOrNextBestMode();
    } else if (HasReachedMoveTarget(lbl_802831A4))
        PickNewPatrolTarget(0);
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80285CA4[] = "Blocking on an async load for CRC=%x.\n";
// The functions from here on are inline: the compiler writes them out in the order of their definitions.

// 0x801DE38C (12 bytes)
inline const CActorModeInfo* CShark::ModeTable() const {
    return m_ModeTable__6CShark;
}

// 0x801DE398 (12 bytes)
inline const CActorModeInfoList* CShark::ModeHierarchy() const {
    return &m_ModeHierarchy__6CShark;
}

// 0x801DE3A4 (48 bytes)
CShark::~CShark() {}

// 0x801DE3D4 (148 bytes)
inline void CShark::Update(float time) {
    if (!Player(this))
        return;
    ActivateOverrideBone__6CActorCFi(this, 13);
    PitchTowardsTarget(time);
    MoveTowardsTarget(time);
    TurnTowardsTarget(time);
    CCreature::Update(time);
}

// 0x801DE468 (104 bytes)
inline int CShark::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__6CShark) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801DE4D0 (100 bytes)
inline void CShark::HandleAllResourcesLoaded(CGeometry* geometry) {
    CCreature::HandleAllResourcesLoaded(geometry);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 13, HeadTrackCallBack, this, 0);
    SetMode(2);
}

// 0x801DE534 (76 bytes)
inline void CShark::HandleCollisionWithPlayer(CActor& player, const CCollision& collision) {
    CCreature::HandleCollisionWithPlayer(player, collision);
    TurnOffCollisionWithPlayer(1.0f);
}

// 0x801DE580 (40 bytes)
inline void CShark::TurnOnCollisionWithPlayer() {
    m_collidesWith |= 8;
    m_alsoIgnores &= ~8;
    unknown928 = 0.0f;
}

// 0x801DE5A8 (32 bytes)
inline void CShark::TurnOffCollisionWithPlayer(float time) {
    unknown928 = time;
    m_collidesWith &= ~8;
    m_alsoIgnores |= 8;
}

// 0x801DE5C8 (200 bytes)
inline void CShark::EnterModeAfterCollisionWithPlayer(CActor&) {
    if (ModeId() == 5) {
        m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
        SetMode(12);
    }
}

// 0x801DE690 (8 bytes)
inline int CShark::EnterRecoverOrNextBestMode() {
    return 0;
}

// 0x801DE698 (84 bytes)
inline void CShark::AdvanceRecoverMode(float) {
    m_increaseScale = 1.0f;
    if (m_countdown.m_hasExpired)
        SetMode(2);
}

// 0x801DE6EC (52 bytes)
inline void CShark::AdvanceDieMode(float) {
    End();
}
