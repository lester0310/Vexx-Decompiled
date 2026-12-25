// Vexx (GJXP51) - Mini games: the opponent of the rings game, states
// Range: 0x801F08D8 - 0x801F0ED0 (1528 bytes, 7 functions)
// Built with -mps-float. Owns .rodata 0x80287B1C-0x80287B50 and .bss 0x8031ED24-0x8031ED30, so the constants must stay literals.
#include "game/minigame_ai_class.hpp"

static inline unsigned int CountOf(const VectorOf<CBaseVexxAI::CStep>& steps) { return steps.m_last - steps.m_first; }
static inline bool HasSteps(const VectorOf<CBaseVexxAI::CStep>& steps) { return CountOf(steps) != 0; }
static inline void ClearIfAny(VectorOf<CBaseVexxAI::CStep>& steps) {
    if (steps.HasItems())
        ClearSteps(&steps);
}

namespace MiniGame {

// 0x801F08D8 (620 bytes)
CState* CChaseState::fn_801F08D8(float, CRingsGameAI* ai) {
    CMiniGameReferee* game = aiGetMinigame(ai);
    if (HasSteps(ai->m_steps))
        return 0;
    if (fn_80198354(ai->m_body)) {
        ClearIfAny(ai->m_steps);
        AddStep(&ai->m_steps, CBaseVexxAI::CStep(0, 0.1f));
    } else if (!ai->fn_801F0538() && !game->IsPlayerStunned(ai->m_body)) {
        CActor* body = ai->m_body;
        if (!IsIt(body))
            return 0;
        CActor* target = ai->m_target();
        if (target && IsTarget(target)) {
            float distance = FlatDistanceSquared(body, target);
            if (Square(3.5f) < distance && distance < Square(5.0f)) {
                if (Absolute(body->fn_800D5650(*target)) < 0.20943952f) {
                    CActor* rival = game->m_rival;
                    if (rival) {
                        float angle = Absolute(body->fn_800D5650(*rival));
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
        if (fn_801F0B44(ai))
            return ai->m_states[1];
        fn_801F0F94(ai);
        if (target) {
            ai->fn_8019A6A0(target->m_position);
            ai->m_speed = lbl_8027D4E4;
        }
    }
    return 0;
}

// 0x801F0B44 (268 bytes)
int CChaseState::fn_801F0B44(CRingsGameAI* ai) {
    CMiniGameReferee* game = aiGetMinigame(ai);
    CActor* body = ai->m_body;
    CActor* chased = game->m_chased;
    static float reach = Square(0.85f);
    if (FlatDistanceSquared(body, chased) < reach) {
        int count = game->m_entryCount;
        for (int i = 0; i < count; ++i) {
            CJinxedMiniGameAI* opponent = game->m_entries[i]->m_opponent;
            bool valid = opponent != 0;
            if (valid) {
                CActor* chased = game->m_chased;
                if (chased == opponent->m_target())
                    return 0;
            }
        }
        if (x_rand2__Fii(0, 3))
            return 1;
    }
    return 0;
}

extern "C" {
// 0x801F0C50 (448 bytes)
CState* Update__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHoldFfP13CStateMachine(CHoldState*, CRingsGameAI* ai) {
    CActor* chased = aiGetMinigame(ai)->m_chased;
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

// 0x801F0E10 (40 bytes)
void fn_801F0E10(int initialize, int priority) {
    if (priority != 65535) {
        return;
    }
    if (initialize == 0) {
        return;
    }
    lbl_8031ED30 = 0;
}
}

// 0x801F0E38 (40 bytes): starts with the first state.
void CRingsGameAI::fn_801F0E38() {
    SetState__13CStateMachineFPQ213CStateMachine6CState(this, m_states[0]);
}

extern "C" {
// 0x801F0E60 (64 bytes)
CRingsGameAI* __ct__Q28MiniGame12CRingsGameAIFv(CRingsGameAI* self) {
    __ct__Q28MiniGame17CJinxedMiniGameAIFUi(self, 2);
    SetMethodTable(self, __vt__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_);
    return self;
}

// 0x801F0EA0 (48 bytes): the destructor of CRingsGameAI
void __dt__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_Fv(CRingsGameAI* self, int flags) {
    SetMethodTable(self, __vt__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_);
    __dt__Q28MiniGame17CJinxedMiniGameAIFv(self, flags);
}
}

}
