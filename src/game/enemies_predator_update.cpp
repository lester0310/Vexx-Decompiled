// Vexx (GJXP51) - Predator: update
// Range: 0x801D82E0 - 0x801D8648 (872 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80285584-0x80285598, so the constants must stay literals.
#include "game/enemies_predators.hpp"

extern "C" {
// 0x801D82E0 (872 bytes)
void Update__4CRexFf(Predator* self, float time) {
    if (!Player(self))
        return;
    if (m_AllCreaturesAreBrainDead__9CCreature) {
        self->V76(1);
        Update__6CActorFf(self, time);
        return;
    }
    self->playerNode = -1;
    self->ownNode = -1;
    int mode = self->ModeId();
    bool near = false;
    if (mode == 19 && FlatDistanceSquared(self, Player(self)) < 7.0f)
        near = true;
    if (!near && ((SettingsOf(self) && UsesChain(SettingsOf(self))) || mode == 5)) {
        Update__16CInterestManagerFf(&self->chain, time);
        fn_800D6328(self, 3);
    } else {
        fn_800D62F0(self, 3);
    }
    if (ModeNumber(self) == 19) {
        self->bodyScale = 1.0f;
        fn_801D3518(&self->target, Player(self));
        MoveTowardsTarget__9CCreatureFf(self, time);
    } else if (ModeNumber(self) == 15) {
        self->bodyScale = 1.0f;
    } else {
        self->bodyScale = 0.0f;
        ResetTargets__10CGeneralAiFv(self);
    }
    if (self->messageTime >= 0.0f) {
        self->messageTime += time;
        if (self->messageTime >= 2.0f) {
            self->active = 0;
            self->mustTurn = 0;
            self->nextNode = -1;
            self->noticed = 0;
            self->messageTime = -1.0f;
        }
    }
    Update__9CCreatureFf(self, time);
    if (mode == 8 || mode == 5 || mode == 22)
        return;
    if (!self->forced) {
        if (self->asleep || !IsAttackable(Player(self))) {
            if (self->ModeId() != 1)
                self->V76(1);
            return;
        }
        if (self->mustTurn) {
            TurnToGrowl__4CRexFf(self, time);
            return;
        }
    }
    if (!self->chaseAsked && !self->restAsked)
        GuardRoom__4CRexFf(self, time);
    else if (self->chasing || self->chaseAsked)
        ApproachPlayer__4CRexFf(self, time);
    else if (self->resting)
        JumpAtPlayer__4CRexFf(self, time);
}
}
