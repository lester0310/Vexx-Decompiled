// Vexx (GJXP51) - Electricute: update of one and of a pair
// Range: 0x801C11B0 - 0x801C1720 (1392 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80282EC4-0x80282ED4 and .bss 0x8031EB78-0x8031EB80, so the constants must stay literals.
#include "game/enemies_electricute.hpp"

extern "C" {
// 0x801C11B0 (1392 bytes)
void Update__9CBlastBugFf(Electricute* self, float time) {
    if (fn_801CD7E8(self)) {
        if (m_AllCreaturesAreBrainDead__9CCreature) {
            Update__6CActorFf(self, time);
            self->V76(1);
            return;
        }
        self->view.angle = -1.0f;
        if (IsSet(self->partner)) {
            Creature* player = Player(self);
            bool joining = ModeNumber(self) == 8 || ModeNumber(self) == 10;
            bool partnerJoining = __rf__17safe_ptrCFv(&self->partner)->ModeId() == 8 || __rf__17safe_ptrCFv(&self->partner)->ModeId() == 10;
            if (joining || partnerJoining || ActorDistanceSquared(self, &__ml__17safe_ptrCFv(&self->partner)) > lbl_8031EB90) {
                if (!joining)
                    self->V76(2);
                if (!partnerJoining)
                    __rf__17safe_ptrCFv(&self->partner)->V76(2);
                BreakFromBuddy__9CBlastBugFv(self);
            } else {
                if (self->leads && player->InvulnerableTime() == 0.0f && !m_bPlayerIsInvincible__13CPlayerObject && !player->IsDead() && self->ModeId() != 5
                    && __rf__17safe_ptrCFv(&self->partner)->ModeId() != 5 && player->ModeId() != 130 && LightningCollidedWithPlayer__9CBlastBugCFv(self)) {
                    self->V76(5);
                    __rf__17safe_ptrCFv(&self->partner)->V76(5);
                    player->V76(130);
                }
                if (reinterpret_cast<Creature*>(sym_CGeneralAi_CTarget_operator(&self->target1312)) == player && player->InvulnerableTime() < 0.0001f) {
                    if (ModeNumber(self) != 7 && ModeNumber(self) != 5 && ModeNumber(self) != 15) {
                        static float nearest = Square(3.0f);
                        if (FlatDistanceSquared(self, &__ml__17safe_ptrCFv(&self->partner)) < nearest)
                            self->V76(7);
                    }
                    if (__rf__17safe_ptrCFv(&self->partner)->ModeId() != 7 && __rf__17safe_ptrCFv(&self->partner)->ModeId() != 5
                        && __rf__17safe_ptrCFv(&self->partner)->ModeId() != 4 && __rf__17safe_ptrCFv(&self->partner)->ModeId() != 15)
                        __rf__17safe_ptrCFv(&self->partner)->V76(4);
                }
            }
        } else {
            AttemptToFormCircuit__9CBlastBugFv(self);
        }
        if (self->ModeId() != 5)
            MoveTowardsTarget__9CCreatureFf(self, time);
        self->V122(time);
        Update__9CCreatureFf(self, time);
    }
}
}
