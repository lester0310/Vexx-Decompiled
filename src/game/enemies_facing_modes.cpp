// Vexx (GJXP51) - Flemblossom 2: creation and modes
// Range: 0x801D0268 - 0x801D0618 (944 bytes, 12 functions)
// Built with -mps-float. Owns .rodata 0x80284614-0x80284630, so the constants must stay literals.
#include "game/creature_species.hpp"

extern "C" {
extern const CActorModeInfo m_ModeTable__13CFlemblossom2[];
extern const CActorModeInfoList m_ModeHierarchy__13CFlemblossom2;
extern const CProperty MemberProperties__13CFlemblossom2[];
extern const void* const __vt__13CFlemblossom2[];  // the method table of CFlemblossom2
void fn_801C3840(CCreature* self, const char* name, const char* className, const char* geometryFileName);  // the constructor of CCreature
void __dt__9CCreatureFv(CCreature* self);
}

// 0x801D0268 (48 bytes)
void CFlemblossom1::EnterDieMode() {
    m_alsoIgnores |= 8;
    CCreature::EnterDieMode();
}

// 0x801D0298 (12 bytes)
const CActorModeInfo* CFlemblossom2::ModeTable() const {
    return m_ModeTable__13CFlemblossom2;
}

// 0x801D02A4 (12 bytes)
const CActorModeInfoList* CFlemblossom2::ModeHierarchy() const {
    return &m_ModeHierarchy__13CFlemblossom2;
}

extern "C" {
// 0x801D02B0 (48 bytes)
void __dt__13CFlemblossom2Fv(CFlemblossom2* self) {
    SetMethodTable(self, __vt__13CFlemblossom2);
    __dt__9CCreatureFv(self);
}

// 0x801D02E0 (120 bytes)
CFlemblossom2* Make__13CFlemblossom2FPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    CFlemblossom2* flower = static_cast<CFlemblossom2*>(operator new(1408));
    fn_801C3840(flower, name, className, geometryFileName);
    SetMethodTable(flower, __vt__13CFlemblossom2);
    flower->m_canAttackNow = 0;
    flower->m_maximumAngle = 0.0f;
    flower->m_hasFixedNudges = 1;
    return flower;
}
}

// 0x801D0358 (64 bytes)
void CFlemblossom2::Setup() {
    CCreature::Setup();
    m_maximumAngle *= 0.5f;
}

// 0x801D0398 (104 bytes)
int CFlemblossom2::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__13CFlemblossom2) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D0400 (136 bytes)
int CFlemblossom2::DoAttack() {
    if (HitStunLeft(Player(this)) < 0.0001f)
        return SetMode(5);
    return SetMode(1);
}

// 0x801D0488 (176 bytes)
void CFlemblossom2::AdvanceAttackMode(float time) {
    if (HitStunLeft(Player(this)) > 0.0001f) {
        SetMode(1);
        return;
    }
    if (m_canAttackNow == 0 && m_animationHasEnded)
        SetMode(1);
    else
        CCreature::AdvanceAttackMode(time);
}

// 0x801D0538 (100 bytes)
int CFlemblossom2::EnterAlertOrNextBestMode() {
    int result = EnterAttackOrNextBestMode();
    if (!result)
        result = SetMode(1);
    return result;
}

// 0x801D059C (76 bytes)
int CFlemblossom2::EnterAttackOrNextBestMode() {
    int result;
    if (m_canAttackNow == 0)
        result = 0;
    else
        result = DoAttack();
    return result;
}

// 0x801D05E8 (48 bytes)
void CFlemblossom2::EnterDieMode() {
    m_alsoIgnores |= 8;
    CCreature::EnterDieMode();
}

extern "C" const float lbl_8028462C = 0.017453292f;  // the scale of a property: from degrees to radians
