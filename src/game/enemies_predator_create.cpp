// Vexx (GJXP51) - Predator: creation
// Range: 0x801D80F0 - 0x801D82E0 (496 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80285560-0x80285584, so the constants must stay literals.
#include "game/enemies_predators.hpp"

// INFERRED: the limits are set in a function of their own; only this gives the order of retail.
inline void SetLookLimits(Look& look) {
    look.lowest.Set(-0.87266463f, -1.0471976f, 0.0f);
    look.highest.Set(0.87266463f, 1.0471976f, 0.0f);
    look.current.Set(0.0f, 0.0f, 0.0f);
}

extern "C" {
// 0x801D80F0 (496 bytes)
PredatorTable* __ct__4CRexFPCcPCcPCc(PredatorTable* self, int type, int name, int file) {
    __ct__9CCreatureFPCcPCcPCc(self, type, name, file);
    self->table = lbl_802C8C08;
    self->messageTime = -1.0f;
    self->mouth.Set(0.0f, 0.0f, 0.0f);
    SetLookLimits(self->look);
    __ct__16CInterestManagerFv(&self->chain);
    self->nav = 0;
    self->nextNode = -1;
    self->lastNode = -1;
    self->playerNode = -1;
    self->ownNode = -1;
    self->callTimer.Clear();
    self->idleTimer.Clear();
    self->waiting = 1;
    self->chasing = 0;
    self->resting = 0;
    self->chaseAsked = 0;
    self->restAsked = 0;
    self->active = 0;
    self->mustTurn = 0;
    self->forced = 0;
    self->held = 0;
    self->toggled = 0;
    self->value1408 = 0.0f;
    self->asleep = 1;
    self->noticed = 0;
    fillWords(self->path, self->path + 4, -1);
    self->callTimer.base = 3.0f;
    self->callTimer.spread = 2.0f;
    self->idleTimer.base = 2.0f;
    self->idleTimer.spread = 1.0f;
    self->callTimer.Restart();
    self->idleTimer.Restart();
    return self;
}
}
