// Vexx (GJXP51) - Rex: update and choice of a target
// Range: 0x801DAAB0 - 0x801DACB4 (516 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x802857BC-0x802857C0, so the constants must stay literals.
#include "game/enemies_rex.hpp"

extern "C" {
// 0x801DAAB0 (228 bytes)
void Update__13CShadowWraithFf(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        if (ModeNumber(self) == 5 || ModeNumber(self) == 12) {
            fn_801D3518(&self->target1368, 0);
            fn_801D3518(&self->target, 0);
        }
        if (HasTurnSetting(self))
            MoveTowardsTarget__9CCreatureFf(self, time);
        self->V122(time);
        Update__9CCreatureFf(self, time);
    }
}

// 0x801DAB94 (288 bytes)
void AdvanceApproachMode__13CShadowWraithFf(Rex* self) {
    Creature* player = Player(self);
    if (IsOutsidePatrolRange__9CCreatureCFRC7vector3(self, self->position) && self->V145(player))
        self->V76(15);
    else if (player->IsDead() || !IsAttackable(player) || !IsHeld(player))
        self->V76(2);
    else
        AttemptToAttackActor__17CBaseShadowWraithFP6CActor(self, Player(self));
}
}
