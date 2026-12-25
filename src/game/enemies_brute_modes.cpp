// Vexx (GJXP51) - Krunk: creation and modes
// Range: 0x801D68E8 - 0x801D6DAC (1220 bytes, 16 functions)
// Built with -mps-float. Owns .rodata 0x80285098-0x802850A8, so the constants must stay literals.
#include "game/creature_species.hpp"

extern "C" {
extern const CActorModeInfo m_ModeTable__6CKrunk[];
extern const CActorModeInfoList m_ModeHierarchy__6CKrunk;
extern const CProperty MemberProperties__6CKrunk[];
extern const void* const __vt__6CKrunk[];  // the method table of CKrunk
extern int lbl_8031EC28;
int sym_CGeneralAi_CTarget_operator(const CGeneralAi::CTarget*);
void fn_801C3840(CCreature* self, const char* name, const char* className, const char* geometryFileName);  // the constructor of CCreature
void __dt__9CCreatureFv(CCreature* self);

// 0x801D68E8 (40 bytes)
void fn_801D68E8(int initialize, int priority) {
    if (priority != 0xFFFF)
        return;
    if (initialize == 0)
        return;
    lbl_8031EC28 = 0;
}
}

// 0x801D6910 (12 bytes)
const CActorModeInfo* CKrunk::ModeTable() const {
    return m_ModeTable__6CKrunk;
}

// 0x801D691C (12 bytes)
const CActorModeInfoList* CKrunk::ModeHierarchy() const {
    return &m_ModeHierarchy__6CKrunk;
}

extern "C" {
// 0x801D6928 (48 bytes)
void __dt__6CKrunkFv(CKrunk* self) {
    SetMethodTable(self, __vt__6CKrunk);
    __dt__9CCreatureFv(self);
}

// 0x801D6958 (92 bytes)
CKrunk* Make__6CKrunkFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    CKrunk* krunk = static_cast<CKrunk*>(operator new(1400));
    fn_801C3840(krunk, name, className, geometryFileName);
    SetMethodTable(krunk, __vt__6CKrunk);
    return krunk;
}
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
    m_turnTarget.fn_801D3518(Player(this));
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
