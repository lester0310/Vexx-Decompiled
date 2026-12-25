// Vexx (GJXP51) - Opponent in the pad game: modes
// Range: 0x801F033C - 0x801F0538 (508 bytes, 8 functions)
// Built with -mps-float. Owns .rodata 0x802879FC-0x80287A04, so the constants must stay literals.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

extern "C" {
// 0x801F033C (96 bytes)
void Setup__Q28MiniGame15CFallAwayGameAIFv(PadOpponent* self) {
    PadWait* wait = static_cast<PadWait*>(operator new(12));
    wait->time = -1.0f;
    wait->table = __vt__Q38MiniGame15CFallAwayGameAI17CStateChaseTarget;
    wait->word8 = -1.0f;
    AddState__13CStateMachineFUiPQ213CStateMachine6CState(self, 0, wait);
}

// 0x801F039C (112 bytes)
void fn_801F039C(PadOpponent* self) {
    PadGame* game = sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(self);
    game->padOfPlayer[self->player->number] = -1;
    link__t8safe_ptr1Z6CActorP6CActor(&self->target, 0);
    self->speed = lbl_8027D4E0;
    self->pad = -1;
    self->previousPad = -1;
    fn_801F04F8(*self->wait);
}

// 0x801F040C (128 bytes)
int fn_801F040C(PadOpponent* self) {
    int isOut = 0;
    if (sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(self)->hasStarted != 0) {
        PadGame* game = sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(self);
        isOut = 0;
        if (fn_8019E9F4(game) == 0)
            isOut = sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(self)->IsOut(self->player) == 0;
    }
    return isOut;
}

// 0x801F048C (48 bytes)
void __dt__Q38MiniGame15CFallAwayGameAI17CStateChaseTargetFv(PadWait* self, int mode) {
    self->table = __vt__Q38MiniGame15CFallAwayGameAI17CStateChaseTarget;
    __dt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFv(self, mode);
}

// 0x801F04BC (56 bytes)
void Setup__Q38MiniGame15CFallAwayGameAI17CStateChaseTargetFP13CStateMachine(PadWait* self, PadOpponent* opponent) {
    fn_801F04F8(self);
    link__t8safe_ptr1Z6CActorP6CActor(&opponent->target, 0);
}

// 0x801F04F4 (4 bytes)
void Exit__Q38MiniGame15CFallAwayGameAI17CStateChaseTargetFP13CStateMachine() {
}

// 0x801F04F8 (20 bytes)
void fn_801F04F8(PadWait* self) {
    self->time = -1.0f;
    self->word8 = -1.0f;
}

// 0x801F050C (44 bytes)
void fn_801F050C() {
    fn_801F01FC(1, 65535);
}
}
