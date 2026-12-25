// Vexx (GJXP51) - Flemblossom 1: creation, update, attack mode
// Range: 0x801D0048 - 0x801D0268 (544 bytes, 8 functions)
// Built with -mps-float. Owns .rodata 0x80284608-0x80284610, so the constants must stay literals.
#include "game/creature_species.hpp"

extern "C" {
extern const CActorModeInfo m_ModeTable__13CFlemblossom1[];
extern const CActorModeInfoList m_ModeHierarchy__13CFlemblossom1;
extern const CProperty MemberProperties__13CFlemblossom1[];
extern const void* const __vt__13CFlemblossom1[];  // the method table of CFlemblossom1
void fn_801C3840(CCreature* self, const char* name, const char* className, const char* geometryFileName);  // the constructor of CCreature
void __dt__9CCreatureFv(CCreature* self);
CFlemblossom1* __ct__13CFlemblossom1FPCcPCcPCc(CFlemblossom1* self, const char* name, const char* className, const char* geometryFileName);

// 0x801D0048 (72 bytes): Make
void Make__13CFlemblossom1FPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    __ct__13CFlemblossom1FPCcPCcPCc(static_cast<CFlemblossom1*>(operator new(1400)), name, className, geometryFileName);
}
}

// 0x801D0090 (12 bytes)
const CActorModeInfo* CFlemblossom1::ModeTable() const {
    return m_ModeTable__13CFlemblossom1;
}

// 0x801D009C (12 bytes)
const CActorModeInfoList* CFlemblossom1::ModeHierarchy() const {
    return &m_ModeHierarchy__13CFlemblossom1;
}

extern "C" {
// 0x801D00A8 (68 bytes)
CFlemblossom1* __ct__13CFlemblossom1FPCcPCcPCc(CFlemblossom1* self, const char* name, const char* className, const char* geometryFileName) {
    fn_801C3840(self, name, className, geometryFileName);
    SetMethodTable(self, __vt__13CFlemblossom1);
    self->m_hasFixedNudges = 1;
    return self;
}

// 0x801D00EC (48 bytes)
void __dt__13CFlemblossom1Fv(CFlemblossom1* self) {
    SetMethodTable(self, __vt__13CFlemblossom1);
    __dt__9CCreatureFv(self);
}
}

// 0x801D011C (104 bytes)
int CFlemblossom1::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__13CFlemblossom1) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D0184 (76 bytes)
void CFlemblossom1::fn_801D0184(float time) {
    if (fn_801CD7E8())
        CCreature::Update(time);
}

// 0x801D01D0 (152 bytes)
void CFlemblossom1::AdvanceAttackMode(float time) {
    if (HitStunLeft(Player(this)) < 0.0001f)
        CCreature::AdvanceAttackMode(time);
    else
        SetMode(1);
}
