// Vexx (GJXP51) - Rex: choice of the next mode near the player
// Range: 0x801DACB4 - 0x801DB414 (1888 bytes, 6 functions)
// Built with -mps-float. Owns .rodata 0x802858C4-0x802858FC and .bss 0x8031EC6C-0x8031EC84, so the constants must stay literals.
#include "game/enemies_rex.hpp"

extern "C" {
// 0x801DACB4 (284 bytes)
void DoRecover__12CShadowCreepFv(Creature* self) {
    if (distance(fn_800D5650(self, Player(self))) > 2.0943952f) {
        ChangeMode(self, 12);
    } else {
        static float nearest = Square(3.0f);
        const float wait = 1.5f;
        if (!(FlatDistanceSquared(self, Player(self)) < nearest)) {
            self->V128();
        } else {
            self->value1308 = wait;
            ChangeMode(self, 19);
        }
    }
}

// 0x801DADD0 (280 bytes)
void AdvanceIdleMode__12CShadowCreepFf(Rex* self) {
    fn_801D3518(&self->target1368, Player(self));
    Creature* player = Player(self);
    if (IsHeld(player) && IsAttackable(player)) {
        if (self->value1308 > 0.0f || (!IgnoreThisTarget__9CCreatureCFRC6CActor(self, Player(self)) && !PlayerHasBackTurned__12CShadowCreepCFv(self)))
            self->V76(19);
        else if (ShouldApproachPlayer__12CShadowCreepFv(self))
            self->V76(4);
    }
}

// 0x801DAEE8 (212 bytes)
int fn_801DAEE8(Creature* self) {
    int changed = EnterApproachOrNextBestMode__9CCreatureFv(self);
    if (!changed && self->ModeId() == 18) {
        self->value1308 = self->attackTime.Pick();
        changed = self->V76(19);
    }
    return changed;
}

// 0x801DAFBC (252 bytes)
void AdvanceHideMode__12CShadowCreepFf(Rex* self) {
    if (self->animationDone) {
        if (fn_801C9B84(self)) {
            self->byte943 = 0;
            SetRendered__6CActorFi(self, 0);
        }
        if (FlatDistanceSquared(self, Player(self)) > REAPPEAR_DISTANCE_SQRD__25_unnamed_ShadowCreep_cpp_) {
            if (!self->V120())
                self->V76(23);
            else if (ShouldApproachPlayer__12CShadowCreepFv(self))
                self->V76(23);
        }
    }
}

// 0x801DB0B8 (540 bytes)
void AdvanceApproachMode__12CShadowCreepFf(Rex* self) {
    Creature* player = Player(self);
    if (IsOutsidePatrolRange__9CCreatureCFRC7vector3(self, self->position) && self->V145(player)) {
        self->V76(15);
    } else if (!IsAttackable(player) || !IsHeld(player)) {
        self->V76(1);
    } else if (!PlayerHasBackTurned__12CShadowCreepCFv(self)) {
        static float nearest = Square(6.0f);
        Vec3 velocity = Velocity(player);
        velocity.y = 0.0f;
        if (AnimationMultiplier__6CActorCFv(self) <= 0.0f || FlatDistanceSquared(self, player) < nearest) {
            self->V76(19);
        } else {
            const float step = 0.015f;
            sym_CActor_SetAnimationMultiplier(self, 1, maxFloat(AnimationMultiplier__6CActorCFv(self) - step, 0.0f));
            ResetTargets__10CGeneralAiFv(self);
        }
    } else {
        sym_CActor_SetAnimationMultiplier(self, 1, 1.0f);
        fn_801D3518(&self->target1368, player);
        AttemptToAttackActor__17CBaseShadowWraithFP6CActor(self, player);
    }
}

// 0x801DB2D4 (320 bytes)
int PlayerHasBackTurned__12CShadowCreepCFv(Rex* self) {
    static float minimumCosine = x_cos__Ff(1.0471976f);
    Creature* player = Player(self);
    Vec3 view = ForwardInWorld__6CActorCFv(player);
    const Vec3& seen = view;
    Vec3 way = player->Position();
    way.SubtractFlat(self->position);
    NormalizeOnly(way);
    return Dot(way, seen) >= minimumCosine;
}
}
