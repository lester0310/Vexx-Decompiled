// Vexx (GJXP51) - Snuffle modes: suck and blow
// Range: 0x801E0D1C - 0x801E10D0 (948 bytes, 19 functions)
// Built with -mps-float. Owns .rodata 0x802862C0-0x802862CC, so the constants must stay literals.
#include "game/creature_species.hpp"

extern "C" {
extern const CActorModeInfo lbl_80286184[];
extern const CActorModeInfoList lbl_8028616C;
extern const CProperty lbl_80286214[];
extern const void* const lbl_802CBAB8[];  // the method table of CSnuffle
void fn_801C3840(CCreature* self, const char* name, const char* className, const char* geometryFileName);  // the constructor of CCreature
void __dt__9CCreatureFv(CCreature* self);

// 0x801E0D1C (12 bytes): slot 74 of the method table, ModeTable
const CActorModeInfo* fn_801E0D1C() {
    return lbl_80286184;
}

// 0x801E0D28 (12 bytes): slot 75, ModeHierarchy
const CActorModeInfoList* fn_801E0D28() {
    return &lbl_8028616C;
}

// The functions of the modes "Suck" and "Blow" in the mode table

// 0x801E0D34 (32 bytes)
void fn_801E0D34(CSnuffle& snuffle) {
    snuffle.fn_801E0FC4();
}

// 0x801E0D54 (32 bytes)
void fn_801E0D54(CSnuffle& snuffle, float time) {
    snuffle.fn_801E0FD4(time);
}

// 0x801E0D74 (32 bytes)
void fn_801E0D74(CSnuffle& snuffle) {
    snuffle.fn_801E1048();
}

// 0x801E0D94 (32 bytes)
void fn_801E0D94(CSnuffle& snuffle) {
    snuffle.fn_801E104C();
}

// 0x801E0DB4 (32 bytes)
void fn_801E0DB4(CSnuffle& snuffle, float time) {
    snuffle.fn_801E1058(time);
}

// 0x801E0DD4 (32 bytes)
void fn_801E0DD4(CSnuffle& snuffle) {
    snuffle.fn_801E10CC();
}

// 0x801E0DF4 (48 bytes): the destructor
void fn_801E0DF4(CSnuffle* self) {
    SetMethodTable(self, lbl_802CBAB8);
    __dt__9CCreatureFv(self);
}

// 0x801E0E24 (128 bytes): Make
CSnuffle* fn_801E0E24(const char* name, const char* className, const char* geometryFileName) {
    CSnuffle* snuffle = static_cast<CSnuffle*>(operator new(1432));
    fn_801C3840(snuffle, name, className, geometryFileName);
    SetMethodTable(snuffle, lbl_802CBAB8);
    snuffle->m_radius = 0.0f;
    snuffle->m_nearForce = 0.0f;
    snuffle->m_farForce = 0.0f;
    snuffle->m_force = 0.0f;
    snuffle->m_coneAngle = 0.0f;
    snuffle->m_blowTime = 0.0f;
    snuffle->m_activeForce = 0.0f;
    return snuffle;
}
}

// 0x801E0EA4 (104 bytes)
int CSnuffle::fn_801E0EA4(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, lbl_80286214) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801E0F0C (92 bytes)
int CSnuffle::fn_801E0F0C() const {
    return Mode(this) == 5 || Mode(this) == 20 || Mode(this) == 19;
}

// 0x801E0F68 (92 bytes)
int CSnuffle::fn_801E0F68() {
    int mode = x_rand2__Fii(0, 1) == 0 ? 20 : 19;
    return SetMode(mode);
}

// 0x801E0FC4 (16 bytes)
void CSnuffle::fn_801E0FC4() {
    m_activeForce = -m_force;
}

// 0x801E0FD4 (116 bytes)
void CSnuffle::fn_801E0FD4(float) {
    fn_801E0A08();
    if (ModeTime() >= m_blowTime)
        SetMode(1);
}

// 0x801E1048 (4 bytes)
void CSnuffle::fn_801E1048() {}

// 0x801E104C (12 bytes)
void CSnuffle::fn_801E104C() {
    m_activeForce = m_force;
}

// 0x801E1058 (116 bytes)
void CSnuffle::fn_801E1058(float) {
    fn_801E0A08();
    if (ModeTime() >= m_blowTime)
        SetMode(1);
}

// 0x801E10CC (4 bytes)
void CSnuffle::fn_801E10CC() {}
