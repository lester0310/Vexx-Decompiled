// Vexx (GJXP51) - Moddax: follows and attacks
// Range: 0x801D6DD8 - 0x801D7064 (652 bytes, 9 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x802850A8-0x80285184, so the constants must stay literals.
// The compiler makes the method table here. The build compares it with retail and links it from a unit of its own (link order).
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802850A8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802850D4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802850F0[] = "Filename not saved in release builds.";
extern const char lbl_80285118[] = "";

extern "C" {
extern const CActorModeInfo m_ModeTable__7CModdax[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
}

extern "C" const CActorModeInfoList m_ModeHierarchy__7CModdax = {m_ModeTable__7CModdax, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__7CModdax[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__7CModdax[] = {
    {0, 0, 0, 0},
};

// 0x801D6DD8 (256 bytes)
void CModdax::AdvanceAttackMode(float) {
    CActor* enemy = m_enemy.Actor();
    m_increaseScale = 1.0f;
    if (!enemy || !IsAttackable(enemy)) {
        EnterIdleOrNextBestMode();
    } else if (m_animationHasEnded) {
        SetMode(0);
        if (HitStunLeft(enemy) > 0.0f)
            EnterRecoverOrNextBestMode();
        else
            EnterAlertOrNextBestMode();
    }
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_8028515C[] = "Blocking on an async load for CRC=%x.\n";

// 0x801D6ED8 (12 bytes)
const CActorModeInfo* CModdax::ModeTable() const {
    return m_ModeTable__7CModdax;
}

// 0x801D6EE4 (12 bytes)
const CActorModeInfoList* CModdax::ModeHierarchy() const {
    return &m_ModeHierarchy__7CModdax;
}

// 0x801D6EF0 (48 bytes)
CModdax::~CModdax() {}

// Retail has no separate copy of the constructor. It has no constant that could have left a trace; the PS2 build has the copy. The game runs the one that is
// expanded in Make.
STRIPPED_BY_LINKER CModdax::CModdax(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {}

// 0x801D6F20 (116 bytes)
void CModdax::Update(float time) {
    if (HasReachablePlayer()) {
        MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

// 0x801D6F94 (104 bytes)
int CModdax::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__7CModdax) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D6FFC (4 bytes)
void CModdax::EnterModeAfterCollisionWithPlayer(CActor&) {}

// 0x801D7000 (8 bytes)
int CModdax::MovesTowardsTargetDuringAttack() const {
    return 0;
}

// 0x801D7008 (92 bytes)
CActor* CModdax::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CModdax(name, className, geometryFileName);
}
