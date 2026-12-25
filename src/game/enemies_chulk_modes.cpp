// Vexx (GJXP51) - Hulk: creation and modes
// Range: 0x801D5CC8 - 0x801D603C (884 bytes, 13 functions)
// Built with -mps-float. Owns .rodata 0x80284F60-0x80284F74, so the constants must stay literals.
#include "game/creature_species.hpp"

extern "C" {
extern const CActorModeInfo m_ModeTable__5CHulk[];
extern const CActorModeInfoList m_ModeHierarchy__5CHulk;
extern const CProperty MemberProperties__5CHulk[];
extern const int lbl_80284F74[3];
extern const void* const __vt__5CHulk[];  // the method table of CHulk
// CActor::SetAnimationMultiplier. The shared class does not have the first number.
void sym_CActor_SetAnimationMultiplier(CActor*, int, float);
void fn_801C3840(CCreature* self, const char* name, const char* className, const char* geometryFileName);  // the constructor of CCreature
void __dt__9CCreatureFv(CCreature* self);
CHulk* __ct__5CHulkFPCcPCcPCc(CHulk* self, const char* name, const char* className, const char* geometryFileName);

// 0x801D5CC8 (72 bytes): Make
void Make__5CHulkFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    __ct__5CHulkFPCcPCcPCc(static_cast<CHulk*>(operator new(1408)), name, className, geometryFileName);
}
}

// 0x801D5D10 (12 bytes)
const CActorModeInfo* CHulk::ModeTable() const {
    return m_ModeTable__5CHulk;
}

// 0x801D5D1C (12 bytes)
const CActorModeInfoList* CHulk::ModeHierarchy() const {
    return &m_ModeHierarchy__5CHulk;
}

extern "C" {
// 0x801D5D28 (72 bytes)
CHulk* __ct__5CHulkFPCcPCcPCc(CHulk* self, const char* name, const char* className, const char* geometryFileName) {
    fn_801C3840(self, name, className, geometryFileName);
    SetMethodTable(self, __vt__5CHulk);
    self->unknown924 = 0.2f;
    return self;
}

// 0x801D5D70 (48 bytes)
void __dt__5CHulkFv(CHulk* self) {
    SetMethodTable(self, __vt__5CHulk);
    __dt__9CCreatureFv(self);
}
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
