// Vexx (GJXP51) - Hulk: walks faster and faster to the player
// Range: 0x801D59EC - 0x801D603C (1616 bytes, 15 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80284E6C-0x80284F80 and .bss 0x8031EC14-0x8031EC1C, so the constants must stay literals.
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80284E6C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80284E98[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80284EB4[] = "Filename not saved in release builds.";
extern const char lbl_80284EDC[] = "";

extern "C" {
extern const void* const __vt__5CHulk[];  // the method table of CHulk
extern const CActorModeInfo m_ModeTable__5CHulk[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
// CActor::SetAnimationMultiplier. The shared class does not have the first number.
void sym_CActor_SetAnimationMultiplier(CActor*, int, float);
void __dt__9CCreatureFv(CCreature* self);
}

// The animations to evade. At the end of the constants, behind those of the functions.
extern const int lbl_80284F74[3];

extern "C" const CActorModeInfoList m_ModeHierarchy__5CHulk = {m_ModeTable__5CHulk, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__5CHulk[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__5CHulk[] = {
    {0, 0, 0, 0},
};

// 0x801D59EC (448 bytes)
int CHulk::TargetIsWithinAttackRange(float factor) const {
    static float minimumCosine = x_cos__Ff(0.7853982f);
    vector3 way = Player(this)->m_position;
    way -= Position();
    vector3 forward = ForwardInWorld();
    NormalizeFlat(way);
    NormalizeFlat(forward);
    if (Dot(forward, way) > minimumCosine)
        return CCreature::TargetIsWithinAttackRange(factor);
    return 0;
}

// 0x801D5BAC (284 bytes)
void CHulk::AdvanceApproachMode(float) {
    CCreature* player = Player(this);
    if (IgnoreThisTarget(*Player(this)) && HitStunLeft(player) < 0.0001f) {
        EnterPatrolOrNextBestMode();
        return;
    }
    if (m_walkSpeed < 1.25f)
        m_walkSpeed += 0.01f;
    sym_CActor_SetAnimationMultiplier(this, 1, m_walkSpeed);
    m_increaseScale = 1.0f;
    if (TargetIsWithinAttackRange(1.0f))
        SetMode(5);
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80284F38[] = "Blocking on an async load for CRC=%x.\n";

// 0x801D5CC8 (72 bytes)
CActor* CHulk::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CHulk(name, className, geometryFileName);
}

// 0x801D5D10 (12 bytes)
const CActorModeInfo* CHulk::ModeTable() const {
    return m_ModeTable__5CHulk;
}

// 0x801D5D1C (12 bytes)
const CActorModeInfoList* CHulk::ModeHierarchy() const {
    return &m_ModeHierarchy__5CHulk;
}

// 0x801D5D28 (72 bytes)
CHulk::CHulk(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {
    unknown924 = 0.2f;
}

// 0x801D5D70 (48 bytes): the destructor
extern "C" void __dt__5CHulkFv(CHulk* self) {
    SetMethodTable(self, __vt__5CHulk);
    __dt__9CCreatureFv(self);
}

// 0x801D5DA0 (64 bytes)
int CHulk::ChooseEvadeAnimationOverlay() {
    return lbl_80284F74[x_rand2__Fii(0, 2)];
}

// 0x801D5DE0 (144 bytes)
void CHulk::Update(float time) {
    if (fn_801CD7E8()) {
        if (ModeId() != 8) {
            MoveTowardsTarget(time);
            TurnTowardsTarget(time);
        }
        CCreature::Update(time);
    }
}

// 0x801D5E70 (104 bytes)
int CHulk::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__5CHulk) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D5ED8 (8 bytes)
int CHulk::BounceAndDamagePlayerOnCollision() const {
    return 0;
}

// 0x801D5EE0 (160 bytes)
int CHulk::EnterApproachOrNextBestMode() {
    CCreature* player = Player(this);
    if (!IgnoreThisTarget(*player) && HitStunLeft(player) < 0.0001f)
        return CCreature::EnterApproachOrNextBestMode();
    return SetMode(2);
}

// 0x801D5F80 (48 bytes)
void CHulk::EnterApproachMode() {
    m_walkSpeed = 0.1f;
    CCreature::EnterApproachMode();
}

// 0x801D5FB0 (72 bytes)
void CHulk::ExitApproachMode() {
    m_walkSpeed = 1.0f;
    sym_CActor_SetAnimationMultiplier(this, 1, 1.0f);
    CCreature::ExitApproachMode();
}

// 0x801D5FF8 (68 bytes)
void CHulk::AdvanceStunnedMode(float) {
    if (m_animationHasEnded)
        EnterApproachOrNextBestMode();
}

extern const int lbl_80284F74[3] = {0, 14, 15};
