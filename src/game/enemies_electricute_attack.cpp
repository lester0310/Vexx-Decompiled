// Vexx (GJXP51) - Electricute: attack
// Range: 0x801C1C78 - 0x801C204C (980 bytes, 3 functions)
// Built with -mps-float. Owns .rodata 0x80282EF8-0x80282F18, so the constants must stay literals.
#include "game/enemies_electricute.hpp"

extern "C" {
// 0x801C1C78 (336 bytes)
void AdvanceApproachMode__9CBlastBugFf(Electricute* self) {
    Creature* player = Player(self);
    SetTargets__10CGeneralAiFP6CActor(self, player);
    if (IgnoreThisTarget__9CCreatureCFRC6CActor(self, player) || (IsEmpty(self->partner) && (player->ModeId() == 130 || player->InvulnerableTime() > 0.0f))) {
        self->V111();
    } else {
        self->bodyScale = 1.0f;
        if (self->countdown.expired || (IsSet(self->partner) && FlatDistanceSquared(self, player) < MAX_ELECTRICAL_ATTACK_RANGE_DISTANCE_SQUARED__22_unnamed_BlastBug_cpp_))
            self->V76(7);
    }
}

// 0x801C1DC8 (280 bytes)
void EnterFlankMode__9CBlastBugFv(Electricute* self) {
    if (self->chargeTime < 0.0f) {
        self->chargeTime = 0.0f;
        self->chargeAnimation = 12;
        PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(self, 12, 1.0f, 1);
        if (IsSet(self->partner) && __rf__17safe_ptrCFv(&self->partner)->ModeId() != 7) {
            Electricute* partner = PartnerOf(self);
            partner->chargeTime = 0.0f;
            partner->chargeAnimation = 13;
            PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(partner, 13, 1.0f, 1);
            partner->V76(7);
        }
    }
    sym_CActor_SetAnimationMultiplier(self, 1, 0.35f);
    self->bodyScale = 1.0f;
    fn_801D3518(&self->target, 0);
}

// 0x801C1EE0 (364 bytes)
void AdvanceAttackMode__9CBlastBugFf(Electricute* self) {
    Creature* player = Player(self);
    self->bodyScale = 1.0f;
    fn_801D3518(&self->target1368, Player(self));
    if (self->ModeTime() > reinterpret_cast<PlayerTimes*>(player)->time1288) {
        float wait = self->attackTime.Pick();
        self->value1308 = wait;
        if (IsSet(self->partner)) {
            Electricute* partner = PartnerOf(self);
            partner->value1308 = wait;
            ResetTargets__10CGeneralAiFv(partner);
            partner->V76(2);
        }
        BounceAndDamage__9CCreatureFR6CActor(self, reinterpret_cast<Attacker*>(player));
        self->V76(2);
    }
}
}
