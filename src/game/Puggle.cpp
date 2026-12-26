// Vexx (GJXP51) - Puggle: charges at the player; when it misses, it turns around
// Range: 0x801D774C - 0x801D80F0 (2468 bytes, 18 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x802852A4-0x802853F8 and .bss 0x8031EC34-0x8031EC4C, so the constants must stay literals.
// The compiler makes the method table here. The build compares it with retail and links it from a unit of its own (link order).
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802852A4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802852D0[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802852EC[] = "Filename not saved in release builds.";
extern const char lbl_80285314[] = "";

extern "C" {
extern const CActorModeInfo m_ModeTable__7CPuggle[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
extern const float lbl_802831A4;  // 0.5
}

extern "C" const CActorModeInfoList m_ModeHierarchy__7CPuggle = {m_ModeTable__7CPuggle, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__7CPuggle[] = {
    {19, "Charge", CPuggle::EnterCharge, CPuggle::AdvanceCharge, CPuggle::ExitCharge, 0, 0, 0},
    {20, "Missed", CPuggle::EnterMissed, CPuggle::AdvanceMissed, CPuggle::ExitMissed, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__7CPuggle[] = {
    {0, 0, 0, 0},
};

// 0x801D774C (544 bytes)
void CPuggle::AdvanceAttackMode(float time) {
    if (FlatDistanceSquared(this, Player(this)) < Square(1.5f)) {
        static float minimumCosine = x_cos__Ff(0.2617994f);
        vector3 forward = ForwardInWorld();
        vector3 way = Player(this)->m_position;
        way -= Position();
        NormalizeFlat(forward);
        NormalizeFlat(way);
        if (Dot(forward, way) > minimumCosine) {
            SetMode(19);
            return;
        }
    }
    CCreature::AdvanceAttackMode(time);
}

static inline vector3 Minus(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }

// 0x801D796C (236 bytes): aims beyond the player
void CPuggle::EnterChargeMode() {
    const float beyond = 1.5f;
    vector3 way = Minus(Player(this)->Position(), Position());
    vector3 point(way.x * beyond + Player(this)->m_position.x, Player(this)->Position().y, way.z * beyond + Player(this)->m_position.z);
    AimAt(this, point);
}

// 0x801D7A58 (576 bytes)
void CPuggle::AdvanceChargeMode(float) {
    if (!IsAttackable(Player(this))) {
        SetMode(1);
        return;
    }
    const float longest = 5.0f;
    if (HasReachedMoveTarget(lbl_802831A4) || ModeTime() > longest) {
        static float minimumCosine = x_cos__Ff(0.87266463f);
        vector3 forward = ForwardInWorld();
        vector3 way = Player(this)->m_position;
        way -= Position();
        NormalizeFlat(forward);
        NormalizeFlat(way);
        if (Dot(forward, way) < minimumCosine)
            SetMode(20);
    }
}

// 0x801D7C98 (452 bytes)
void CPuggle::AdvanceMissedMode(float) {
    static float minimumCosine = x_cos__Ff(0.2617994f);
    vector3 forward = ForwardInWorld();
    vector3 way = Player(this)->m_position;
    way -= Position();
    NormalizeFlat(forward);
    NormalizeFlat(way);
    if (Dot(forward, way) > minimumCosine)
        SetMode(2);
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_802853D0[] = "Blocking on an async load for CRC=%x.\n";

// 0x801D7E5C (12 bytes)
const CActorModeInfo* CPuggle::ModeTable() const {
    return m_ModeTable__7CPuggle;
}

// 0x801D7E68 (12 bytes)
const CActorModeInfoList* CPuggle::ModeHierarchy() const {
    return &m_ModeHierarchy__7CPuggle;
}

// 0x801D7E74 (32 bytes)
void CPuggle::EnterMissed(CActor& actor) {
    static_cast<CPuggle&>(actor).EnterMissedMode();
}

// 0x801D7E94 (32 bytes)
void CPuggle::AdvanceMissed(CActor& actor, float time) {
    static_cast<CPuggle&>(actor).AdvanceMissedMode(time);
}

// 0x801D7EB4 (4 bytes)
void CPuggle::ExitMissed(CActor&) {}

// 0x801D7EB8 (32 bytes)
void CPuggle::EnterCharge(CActor& actor) {
    static_cast<CPuggle&>(actor).EnterChargeMode();
}

// 0x801D7ED8 (32 bytes)
void CPuggle::AdvanceCharge(CActor& actor, float time) {
    static_cast<CPuggle&>(actor).AdvanceChargeMode(time);
}

// 0x801D7EF8 (4 bytes)
void CPuggle::ExitCharge(CActor&) {}

// 0x801D7EFC (48 bytes)
CPuggle::~CPuggle() {}

// Retail has no separate copy of the constructor. It has no constant that could have left a trace; the PS2 build has the copy. The game runs the one that is
// expanded in Make.
STRIPPED_BY_LINKER CPuggle::CPuggle(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {}

// 0x801D7F2C (116 bytes)
void CPuggle::Update(float time) {
    if (HasReachablePlayer()) {
        MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

// 0x801D7FA0 (104 bytes)
int CPuggle::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__7CPuggle) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D8008 (68 bytes)
int CPuggle::BounceAndDamagePlayerOnCollision() const {
    return ModeNumber(this) == 19 || ModeNumber(this) == 5;
}

// 0x801D804C (92 bytes)
CActor* CPuggle::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CPuggle(name, className, geometryFileName);
}

// 0x801D80A8 (72 bytes)
void CPuggle::EnterMissedMode() {
    ResetTargets();
    m_turnTarget.Set(Player(this));
}
