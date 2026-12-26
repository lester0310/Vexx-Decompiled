// Vexx (GJXP51) - Krunk: charges at the player
// Range: 0x801D603C - 0x801D6DD8 (3484 bytes, 22 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80284F80-0x802850A8 and .bss 0x8031EC1C-0x8031EC2C, so the constants must stay literals.
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80284F80[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80284FAC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80284FC8[] = "Filename not saved in release builds.";
extern const char lbl_80284FF0[] = "";

extern "C" {
extern const void* const __vt__6CKrunk[];  // the method table of CKrunk
extern const CActorModeInfo m_ModeTable__6CKrunk[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
extern const float lbl_802831A4;  // 0.5
int sym_CGeneralAi_CTarget_operator(const CGeneralAi::CTarget*);
void __dt__9CCreatureFv(CCreature* self);
}

extern "C" const CActorModeInfoList m_ModeHierarchy__6CKrunk = {m_ModeTable__6CKrunk, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__6CKrunk[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031EC28).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

// 0x801D603C (236 bytes)
void CKrunk::Update(float time) {
    if (fn_801CD7E8()) {
        if (Mode(this) != 3 && Mode(this) != 4 && Mode(this) != 5)
            m_increaseScale = 0.0f;
        if (ModeId() != 12) {
            MoveTowardsTarget(time);
            TurnTowardsTarget(time);
        }
        CCreature::Update(time);
    }
}

extern "C" const CProperty MemberProperties__6CKrunk[] = {
    {0, 0, 0, 0},
};

// 0x801D6128 (536 bytes)
void CKrunk::HandleCollisionWithPlayer(CActor& player, const CCollision& collision) {
    if (ModeId() != 5) {
        CCreature::HandleCollisionWithPlayer(player, collision);
    } else if (Attacker(player).m_bounceKind == 2) {
        m_isDying = 1;
        SetHealth__6CActorFfii(this, 1, 1, 0.0f);
    } else {
        vector3 way = player.m_position;
        SubtractFlat(way, m_position);
        if (!NormalizeOnly(way))
            way.Set(1.0f, 0.0f, 0.0f);
        if (Dot(way, ForwardInWorld()) >= 0.7f) {
            BounceAndDamage(player);
            m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
            SetMode(12);
        }
    }
}

// 0x801D6340 (552 bytes)
void CKrunk::AdvanceApproachMode(float time) {
    m_increaseScale = 1.0f;
    if (FlatDistanceSquared(this, Player(this)) < m_approachDistance * m_approachDistance) {
        static float minimumCosine = x_cos__Ff(1.0471976f);
        vector3 forward = ForwardInWorld();
        vector3 way = Player(this)->m_position;
        way -= Position();
        NormalizeFlat(forward);
        NormalizeFlat(way);
        if (Dot(forward, way) > minimumCosine) {
            SetMode(5);
            return;
        }
    }
    CCreature::AdvanceApproachMode(time);
}

// 0x801D6568 (424 bytes)
void CKrunk::EnterAttackMode() {
    vector3 way = Player(this)->m_position;
    way -= Position();
    Normalize(way);
    const float beyond = 3.5f;
    vector3 point(way.x * beyond + Player(this)->m_position.x, Player(this)->Position().y, way.z * beyond + Player(this)->m_position.z);
    AimAt(this, point);
}

// 0x801D6710 (472 bytes)
void CKrunk::AdvanceAttackMode(float) {
    if (!IsAttackable(Player(this))) {
        SetMode(1);
        return;
    }
    m_increaseScale = 1.0f;
    if (HasReachedMoveTarget(lbl_802831A4)) {
        vector3 forward = ForwardInWorld();
        vector3 way = Player(this)->m_position;
        forward.y = 0.0f;
        SubtractFlat(way, m_position);
        float angle = AngleBetween(forward, way);
        int mode = 5;
        if (angle > 0.87266463f)
            mode = 12;
        SetMode(mode);
    }
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80285070[] = "Blocking on an async load for CRC=%x.\n";

// 0x801D68E8 (40 bytes): the compiler made it in the original, for a static variable of a header
extern "C" void fn_801D68E8(int initialize, int priority) {
    if (priority != 0xFFFF)
        return;
    if (initialize == 0)
        return;
    staticObject.m_value = 0;
}

// 0x801D6910 (12 bytes)
const CActorModeInfo* CKrunk::ModeTable() const {
    return m_ModeTable__6CKrunk;
}

// 0x801D691C (12 bytes)
const CActorModeInfoList* CKrunk::ModeHierarchy() const {
    return &m_ModeHierarchy__6CKrunk;
}

// 0x801D6928 (48 bytes): the destructor
extern "C" void __dt__6CKrunkFv(CKrunk* self) {
    SetMethodTable(self, __vt__6CKrunk);
    __dt__9CCreatureFv(self);
}

inline CKrunk::CKrunk(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {}

// 0x801D6958 (92 bytes)
CActor* CKrunk::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CKrunk(name, className, geometryFileName);
}

// 0x801D69B4 (64 bytes)
void CKrunk::Setup() {
    CCreature::Setup();
    unknown944 = 1;
    unknown1192 = -1.0f;
}

// 0x801D69F4 (104 bytes)
int CKrunk::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__6CKrunk) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D6A5C (60 bytes)
void CKrunk::DetectAndTargetPlayer() {
    if (ModeId() != 5)
        CCreature::DetectAndTargetPlayer();
}

// 0x801D6A98 (160 bytes)
int CKrunk::EnterAlertOrNextBestMode() {
    if (ModeId() == 3 || HitStunLeft(Player(this)) != 0.0f)
        return 0;
    return SetMode(3);
}

// 0x801D6B38 (148 bytes)
int CKrunk::EnterApproachOrNextBestMode() {
    int result;
    if (sym_CGeneralAi_CTarget_operator(&m_enemy) == 0)
        result = EnterIdleOrNextBestMode();
    else if (ModeId() != 4)
        result = SetMode(4);
    else
        result = 0;
    return result;
}

// 0x801D6BCC (56 bytes)
int CKrunk::EnterRecoverOrNextBestMode() {
    return SetMode(1);
}

// 0x801D6C04 (56 bytes)
void CKrunk::EnterAlertMode() {
    const float speed = 7.0f;
    CCreature::EnterAlertMode();
    m_speedMultiplier = speed;
}

// 0x801D6C3C (108 bytes)
void CKrunk::AdvanceAlertMode(float) {
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
    if (m_animationHasEnded)
        SetMode(4);
}

// 0x801D6CA8 (56 bytes)
void CKrunk::ExitAlertMode() {
    CCreature::ExitAlertMode();
    m_speedMultiplier = 1.0f;
}

// 0x801D6CE0 (4 bytes)
void CKrunk::ExitAttackMode() {
}

// 0x801D6CE4 (200 bytes)
void CKrunk::AdvanceRecoverMode(float) {
    if (m_animationHasEnded) {
        CActor* enemy = m_enemy.Actor();
        if (!enemy || IgnoreThisTarget(*enemy) || !DetectPlayer())
            SetMode(2);
        else
            SetMode(3);
    }
}

// 0x801D6DAC (44 bytes)
extern "C" void fn_801D6DAC() {
    fn_801D68E8(1, 0xFFFF);
}
