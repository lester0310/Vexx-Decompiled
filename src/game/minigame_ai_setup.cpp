// Vexx (GJXP51) - Mini games: the opponent, setup
// Range: 0x801F0ED0 - 0x801F10D4 (516 bytes, 10 functions)
// Built with -mps-float. Owns .rodata 0x80287B80-0x80287B88, so the constants must stay literals.
#include "game/minigame_decls.hpp"

extern "C" {
// 0x801F0ED0 (124 bytes)
void Setup__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_Fv(int argument0) {
    fn_801F068C(argument0);
    Result___nw__FUi* value1c = static_cast<Result___nw__FUi*>(operator new(4));
    AddState__13CStateMachineFUiPQ213CStateMachine6CState(argument0, 0, reinterpret_cast<Result___nw__FUi*>(fn_801F0F4C(reinterpret_cast<Argument0_fn_801F0F4C*>(value1c))));
    Result___nw__FUi* value38 = static_cast<Result___nw__FUi*>(operator new(8));
    value38->field0 = reinterpret_cast<int>(&lbl_802D1230);
    value38->field4 = 0.0f;
    AddState__13CStateMachineFUiPQ213CStateMachine6CState(argument0, 1, value38);
}

// 0x801F0F4C (20 bytes)
int fn_801F0F4C(Argument0_fn_801F0F4C* argument0) {
    argument0->field0 = reinterpret_cast<int>(&lbl_802D1278);
    return reinterpret_cast<int>(argument0);
}

// 0x801F0F60 (48 bytes)
void fn_801F0F60(Argument0_fn_801F0F60* argument0, int argument1) {
    argument0->field0 = reinterpret_cast<int>(&lbl_802D1278);
    __dt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFv(reinterpret_cast<Argument0_fn_801F0870*>(argument0), argument1);
}

// 0x801F0F90 (4 bytes)
void fn_801F0F90() {
}

// 0x801F0F94 (128 bytes)
void fn_801F0F94(AiChaseMode* self, MinigameAi* ai) {
    AiBody* body = ai->body;
    JinxedMinigame* game = aiGetMinigame(ai);
    AiBody* found = fn_801A043C(game, body);
    if (found) {
        AiTarget_Set(&ai->target, found);
        fn_801A0484(game, ai, 0);
    } else {
        AiBody* next = fn_8019FE00(game, ai);
        AiTarget_Set(&ai->target, next);
    }
}

// 0x801F1014 (4 bytes)
void fn_801F1014() {
}

// 0x801F1018 (48 bytes)
void __dt__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHoldFv(Argument0_fn_801F1018* argument0, int argument1) {
    argument0->field0 = reinterpret_cast<int>(&lbl_802D1230);
    __dt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFv(reinterpret_cast<Argument0_fn_801F0870*>(argument0), argument1);
}

// 0x801F1048 (92 bytes)
void Setup__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHoldFP13CStateMachine(AiChaseMode* self, MinigameAi* ai) {
    AiBody* chased = aiGetMinigame(ai)->chased;
    AiTarget_Set(&ai->target, chased);
    MoveTo__11CBaseVexxAIFRC7vector3(ai, &chased->position);
    self->elapsed = 0.0f;
}

// 0x801F10A4 (4 bytes)
void Exit__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHoldFP13CStateMachine() {
}

// 0x801F10A8 (44 bytes)
void fn_801F10A8() {
    fn_801F0E10(1, 65535);
}
}
