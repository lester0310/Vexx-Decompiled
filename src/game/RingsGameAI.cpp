// Vexx (GJXP51) - MiniGame::CRingsGameAI: the opponent of the computer in the rings game, and its two states
// Range: 0x801F08D8 - 0x801F10D4 (2044 bytes, 17 functions). The file name is from the PS2 build (names of static variables).
// Built with -mps-float. Owns .rodata 0x80287AAC-0x80287B88 and .bss 0x8031ED24-0x8031ED34, so the constants must stay literals.
#include "game/minigame_ai_class.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80287AAC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80287AD8[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80287AF4[] = "Filename not saved in release builds.";

void __sinit_RingsGameAI_cpp(int initialize, int priority);
}

static inline unsigned int CountOf(const VectorOf<CBaseVexxAI::CStep>& steps) { return steps.m_last - steps.m_first; }
static inline bool HasSteps(const VectorOf<CBaseVexxAI::CStep>& steps) { return CountOf(steps) != 0; }
static inline void ClearIfAny(VectorOf<CBaseVexxAI::CStep>& steps) {
    if (steps.HasItems())
        ClearSteps(&steps);
}

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031ED30).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

namespace MiniGame {

// 0x801F08D8 (620 bytes)
CState* CRingsGameAI::CStateCollect::Update(float, CStateMachine* machine) {
    CRingsGameAI* ai = static_cast<CRingsGameAI*>(machine);
    CRingsGameReferee* game = aiGetMinigame(ai);
    if (HasSteps(ai->m_steps))
        return 0;
    if (IsPlayerInLedgeGrabMode__13CPlayerObjectCFv(ai->m_body)) {
        ClearIfAny(ai->m_steps);
        AddStep(&ai->m_steps, CBaseVexxAI::CStep(0, 0.1f));
    } else if (!ai->GetUpFromStun() && !game->IsPlayerStunned(ai->m_body)) {
        CActor* body = ai->m_body;
        if (!IsIt(body))
            return 0;
        CActor* target = ai->m_target();
        if (target && IsTarget(target)) {
            float distance = FlatDistanceSquared(body, target);
            if (Square(3.5f) < distance && distance < Square(5.0f)) {
                if (Absolute(body->YawTo(*target)) < 0.20943952f) {
                    CActor* rival = game->m_hole;
                    if (rival) {
                        float angle = Absolute(body->YawTo(*rival));
                        if (angle > 1.527163f && angle < 1.6144296f) {
                            ai->MoveTo(target->m_position);
                            ai->m_speed = lbl_8027D4E4;
                            AddStep(&ai->m_steps, CBaseVexxAI::CStep(7, 0.1f));
                            AddStep(&ai->m_steps, CBaseVexxAI::CStep(0, 0.25f));
                            return 0;
                        }
                    }
                }
            }
        }
        if (CheckForAttackingNearbyPlayer(ai))
            return ai->m_states[1];
        UpdateRingTarget(ai);
        if (target) {
            ai->NavigateToTarget(target->m_position);
            ai->m_speed = lbl_8027D4E4;
        }
    }
    return 0;
}

// 0x801F0B44 (268 bytes)
int CRingsGameAI::CStateCollect::CheckForAttackingNearbyPlayer(CJinxedMiniGameAI* ai) {
    CRingsGameReferee* game = aiGetMinigame(ai);
    CActor* body = ai->m_body;
    CActor* chased = game->m_vexx;
    static float reach = Square(0.85f);
    if (FlatDistanceSquared(body, chased) < reach) {
        int count = game->m_playerCount;
        for (int i = 0; i < count; ++i) {
            CJinxedMiniGameAI* opponent = OpponentOf(game->m_players[i]);
            bool valid = opponent != 0;
            if (valid) {
                CActor* chased = game->m_vexx;
                if (chased == opponent->m_target())
                    return 0;
            }
        }
        if (x_rand2__Fii(0, 3))
            return 1;
    }
    return 0;
}

// 0x801F0C50 (448 bytes)
// Name INFERRED (not recovered): describes what the code does.
CState* CRingsGameAI::CStateAttack::Update(float, CStateMachine* machine) {
    CRingsGameAI* ai = static_cast<CRingsGameAI*>(machine);
    CActor* chased = aiGetMinigame(ai)->m_vexx;
    CActor* body = ai->m_body;
    if (!IsIt(chased) || !IsIt(body)) {
        ai->m_speed = lbl_8027D4E0;
        if (x_rand2__Fii(0, 99) < 69) {
            AddStep(&ai->m_steps, CBaseVexxAI::CStep(0, 0.35f));
            AddStep(&ai->m_steps, CBaseVexxAI::CStep(9, 0.0f));
        } else if (!IsIt(body)) {
            AddStep(&ai->m_steps, CBaseVexxAI::CStep(2, 0.0f));
        }
    } else if (x_rand2__Fii(0, 99) < 60) {
        AddStep(&ai->m_steps, CBaseVexxAI::CStep(0, 0.25f));
        AddStep(&ai->m_steps, CBaseVexxAI::CStep(9, 0.0f));
        ai->m_speed = lbl_8027D4E0;
    } else {
        ai->m_speed = lbl_8027D4E0;
        AddThreeSteps(ai->m_steps, 1, 0.1f);
    }
    return ai->m_states[0];
}

extern "C" {
// 0x801F0E10 (40 bytes)
void __sinit_RingsGameAI_cpp(int initialize, int priority) {
    if (priority != 65535) {
        return;
    }
    if (initialize == 0) {
        return;
    }
    staticObject.m_value = 0;
}
}

// 0x801F0E38 (40 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CRingsGameAI::StartAI() { SetState(m_states[0]); }

// 0x801F0E60 (64 bytes)
CRingsGameAI::CRingsGameAI() : CJinxedMiniGameAI(2) {}

// 0x801F0EA0 (48 bytes)
CRingsGameAI::~CRingsGameAI() {}

extern "C" {
// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_80287B50[] = "Blocking on an async load for CRC=%x.\n";
// Constants that only functions removed by the linker used. INFERRED: their type.
extern const float lbl_80287B78 = 0.0f;
extern const float lbl_80287B7C = 0.0f;
}

// 0x801F0ED0 (124 bytes)
// Port: give CStateAttack a constructor that sets its member. Here it would leave a copy of itself, which the original linker removed.
void CRingsGameAI::Setup() {
    CJinxedMiniGameAI::Setup();
    AddState(0, new CStateCollect);
    CStateAttack* attack = new CStateAttack;
    attack->m_elapsed = 0.0f;
    AddState(1, attack);
}

// 0x801F0F4C (20 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
CRingsGameAI::CStateCollect::CStateCollect() {}

// 0x801F0F60 (48 bytes)
CRingsGameAI::CStateCollect::~CStateCollect() {}

// 0x801F0F90 (4 bytes)
void CRingsGameAI::CStateCollect::Setup(CStateMachine*) {}

// 0x801F0F94 (128 bytes)
void CRingsGameAI::CStateCollect::UpdateRingTarget(CJinxedMiniGameAI* ai) {
    CActor* body = ai->m_body;
    CRingsGameReferee* game = aiGetMinigame(ai);
    CActor* found = game->GetRingClosestToPlayer(body);
    if (found) {
        ai->m_target.Link(found);
        game->SetGoal(ai, 0);
    } else {
        CActor* next = game->ChooseGoal(ai);
        ai->m_target.Link(next);
    }
}

// 0x801F1014 (4 bytes)
void CRingsGameAI::CStateCollect::Exit(CStateMachine*) {}

// 0x801F1018 (48 bytes)
// Name INFERRED (not recovered): describes what the code does.
CRingsGameAI::CStateAttack::~CStateAttack() {}

// 0x801F1048 (92 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CRingsGameAI::CStateAttack::Setup(CStateMachine* machine) {
    CRingsGameAI* ai = static_cast<CRingsGameAI*>(machine);
    CActor* chased = aiGetMinigame(ai)->m_vexx;
    ai->m_target.Link(chased);
    ai->MoveTo(chased->m_position);
    m_elapsed = 0.0f;
}

// 0x801F10A4 (4 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CRingsGameAI::CStateAttack::Exit(CStateMachine*) {}

}

// 0x801F10A8 (44 bytes)
extern "C" void _GLOBAL__I_RingsGameAI_cpp() { __sinit_RingsGameAI_cpp(1, 65535); }
