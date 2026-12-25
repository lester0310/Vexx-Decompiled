// Vexx (GJXP51) - Mini games: the opponent of the rings game, setup
// Range: 0x801F0ED0 - 0x801F10D4 (516 bytes, 10 functions)
// Built with -mps-float. Owns .rodata 0x80287B80-0x80287B88, so the constants must stay literals.
#include "game/minigame_ai_class.hpp"

extern "C" void fn_801F0E10(int initialize, int priority);

namespace MiniGame {

extern "C" {
// 0x801F0ED0 (124 bytes)
void Setup__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_Fv(CRingsGameAI* self) {
    fn_801F068C(self);
    CChaseState* chase = static_cast<CChaseState*>(operator new(4));
    AddState__13CStateMachineFUiPQ213CStateMachine6CState(self, 0, fn_801F0F4C(chase));
    CHoldState* hold = static_cast<CHoldState*>(operator new(8));
    hold->m_methodTable = __vt__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHold;
    hold->m_elapsed = 0.0f;
    AddState__13CStateMachineFUiPQ213CStateMachine6CState(self, 1, hold);
}

// 0x801F0F4C (20 bytes): the constructor of CChaseState
CChaseState* fn_801F0F4C(CChaseState* self) {
    self->m_methodTable = lbl_802D1278;
    return self;
}

// 0x801F0F60 (48 bytes): its destructor
void fn_801F0F60(CChaseState* self, int flags) {
    self->m_methodTable = lbl_802D1278;
    __dt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFv(self, flags);
}

// 0x801F0F90 (4 bytes): Setup of CChaseState
void fn_801F0F90() {
}
}

// 0x801F0F94 (128 bytes)
void CChaseState::fn_801F0F94(CRingsGameAI* ai) {
    CActor* body = ai->m_body;
    CMiniGameReferee* game = aiGetMinigame(ai);
    CActor* found = game->fn_801A043C(body);
    if (found) {
        ai->m_target.Link(found);
        game->fn_801A0484(ai, 0);
    } else {
        CActor* next = game->fn_8019FE00(ai);
        ai->m_target.Link(next);
    }
}

extern "C" {
// 0x801F1014 (4 bytes): Exit of CChaseState
void fn_801F1014() {
}

// 0x801F1018 (48 bytes): the destructor of CHoldState
void __dt__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHoldFv(CHoldState* self, int flags) {
    self->m_methodTable = __vt__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHold;
    __dt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFv(self, flags);
}

// 0x801F1048 (92 bytes)
void Setup__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHoldFP13CStateMachine(CHoldState* self, CRingsGameAI* ai) {
    CActor* chased = aiGetMinigame(ai)->m_chased;
    ai->m_target.Link(chased);
    ai->MoveTo(chased->m_position);
    self->m_elapsed = 0.0f;
}

// 0x801F10A4 (4 bytes)
void Exit__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHoldFP13CStateMachine() {
}

// 0x801F10A8 (44 bytes)
void fn_801F10A8() {
    fn_801F0E10(1, 65535);
}
}

}
