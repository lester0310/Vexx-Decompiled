// Vexx (GJXP51) - Opponent in the pad game: construction
// Range: 0x801F01FC - 0x801F033C (320 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x802879F0-0x802879F4, so the constants must stay literals.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

extern "C" {
// 0x801F01FC (60 bytes)
void fn_801F01FC(int construct, int priority) {
    if (priority != 65535)
        return;
    if (construct == 0)
        return;
    lbl_8031ED14 = 0;
    lbl_8031ED18 = Square(0.25f);
}

// 0x801F0238 (40 bytes)
void fn_801F0238(PadOpponent* self) {
    SetState__13CStateMachineFPQ213CStateMachine6CState(self, *self->wait);
}

// 0x801F0260 (128 bytes)
PadOpponent* __ct__Q28MiniGame15CFallAwayGameAIFv(PadOpponent* self) {
    __ct__Q28MiniGame17CJinxedMiniGameAIFUi(self, 1);
    self->table = __vt__Q28MiniGame15CFallAwayGameAI;
    createList(&self->freePads, 64, 0, ListAllocator());
    createList(&self->usedPads, 64, 0, ListAllocator());
    self->pad = -1;
    self->previousPad = -1;
    return self;
}

// 0x801F02E0 (92 bytes)
void __dt__Q28MiniGame15CFallAwayGameAIFv(PadOpponent* self, int mode) {
    self->table = __vt__Q28MiniGame15CFallAwayGameAI;
    destroyList(&self->usedPads, 2);
    destroyList(&self->freePads, 2);
    __dt__Q28MiniGame17CJinxedMiniGameAIFv(self, mode);
}
}
