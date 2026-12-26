// Vexx (GJXP51) - MiniGame::CJinxedMiniGameAI: what all opponents of the computer in the mini games share
// Range: 0x801F0538 - 0x801F08D8 (928 bytes, 15 functions). The file name is from the PS2 build (names of static variables).
// Built with -mps-float. Owns .rodata 0x80287A04-0x80287AAC, so the constants must stay literals.
#include "game/player.hpp"
#include "game/minigame_state.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80287A04[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80287A30[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80287A4C[] = "Filename not saved in release builds.";

int x_irand__Fii(int low, int high);
void AddStep(VectorOf<CBaseVexxAI::CStep>*, const CBaseVexxAI::CStep&) __asm__("push_back__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ211CBaseVexxAI14AIPlayerAction");
void ClearSteps(VectorOf<CBaseVexxAI::CStep>*) __asm__("clear__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__Fv");
void __sinit_JinxedMiniGameAI_cpp(int construct, int priority);
}

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031ED20).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

namespace MiniGame {

static inline float ModeTimeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_time : 0.0f; }
static inline int IsDead(const CActor* actor) {
    const CActorHealth* health = actor->m_health.Get();
    return health == 0 || health->m_health <= 0.0f;
}

// 0x801F0538 (252 bytes): gets up after a while, by pressing two buttons.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CJinxedMiniGameAI::GetUpFromStun() {
    CActor* player = m_body;
    const float shortest = 0.45f;
    if (player && static_cast<CMiniGameReferee*>(static_cast<CJinxedLevel*>(m_level)->m_referee)->IsPlayerStunned(player) && ModeTimeOf(player) > shortest
        && x_irand__Fii(0, 29) == 0) {
        VectorOf<CStep>& steps = m_steps;
        if (steps.HasItems())
            ClearSteps(&steps);
        float now = 0.0f;
        AddStep(&steps, CStep(1, now));
        AddStep(&steps, CStep(9, now));
        return 1;
    }
    return 0;
}

extern "C" {
// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_80287A7C[] = "Blocking on an async load for CRC=%x.\n";
// A constant that only a function removed by the linker used. INFERRED: its type.
extern const float lbl_80287AA4 = 0.0f;

// 0x801F0634 (40 bytes)
void __sinit_JinxedMiniGameAI_cpp(int construct, int priority) {
    if (priority == 65535 && construct)
        staticObject.m_value = 0;
}
}

// 0x801F065C (48 bytes)
CJinxedMiniGameAI::~CJinxedMiniGameAI() {}

// 0x801F068C (56 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CJinxedMiniGameAI::Setup() {
    CActor::Setup();
    AddPublicSetting(static_cast<PublicSettingType>(524288));
}

// 0x801F06C4 (12 bytes)
CMiniGameReferee* CJinxedMiniGameAI::GetMiniGameRef() const { return static_cast<CMiniGameReferee*>(static_cast<CJinxedLevel*>(m_level)->m_referee); }

// 0x801F06D0 (60 bytes)
CJinxedMiniGameAI::CJinxedMiniGameAI(unsigned int states) : CBaseVexxAI(states) {}

// 0x801F070C (140 bytes): may the opponent move?
int CJinxedMiniGameAI::ShouldUpdate() const {
    int should = 0;
    CMiniGameReferee* referee = static_cast<CMiniGameReferee*>(static_cast<CJinxedLevel*>(m_level)->m_referee);
    if (referee->m_isPlaying && !referee->RoundOver() && !IsDead(m_body))
        should = 1;
    return should;
}

// 0x801F0798, 0x801F07E0 and 0x801F0828 (72 bytes each): the state decides what the opponent does.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CJinxedMiniGameAI::HandleDamage(CActor* attacker) {
    if (m_state)
        static_cast<CMiniGameState*>(m_state)->HandleDamage(this, attacker);
}
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CJinxedMiniGameAI::HandleSuccessfulAttack(CPlayerObject* victim) {
    if (m_state)
        static_cast<CMiniGameState*>(m_state)->HandleSuccessfulAttack(this, victim);
}
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CJinxedMiniGameAI::HandleCollision(CActor* other) {
    if (m_state)
        static_cast<CMiniGameState*>(m_state)->HandleCollision(this, other);
}

// 0x801F0870 - 0x801F08AC
CMiniGameState::~CMiniGameState() {}
void CMiniGameState::HandleDamage(CJinxedMiniGameAI*, CActor*) {}
void CMiniGameState::HandleSuccessfulAttack(CJinxedMiniGameAI*, CPlayerObject*) {}
void CMiniGameState::HandleCollision(CJinxedMiniGameAI*, CActor*) {}

}

// 0x801F08AC (44 bytes): the static initializer
extern "C" void _GLOBAL__I_JinxedMiniGameAI_cpp() { __sinit_JinxedMiniGameAI_cpp(1, 65535); }
