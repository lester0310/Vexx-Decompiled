// Vexx (GJXP51) - Flymbee: approach to the player and attacks from behind
// Range: 0x801D1B88 - 0x801D2384 (2044 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x80284930-0x80284960, so the constants must stay literals.
#include "game/enemies_flymbee.hpp"

extern "C" {
// 0x801D1B88 (644 bytes)
void AdvanceApproachMode__8CFlymbeeFf(Flymbee* self, float time) {
    const float longest = 1.0f;
    SetTargets__10CGeneralAiFP6CActor(self, Player(self));
    if (self->approachTime >= 0.0f)
        self->approachTime += time;
    if (IgnoreThisTarget__9CCreatureCFRC6CActor(self, TargetActor(self->target1312))) {
        self->V101();
        return;
    }
    self->bodyScale = 1.0f;
    if (self->V144(1.0f)) {
        int ready = 0;
        if (self->approachTime < 0.0f || self->approachTime > longest)
            ready = 1;
        Vec3 way = self->position;
        way -= Player(self)->Position();
        Vec3 forward = ForwardInWorld__6CActorCFv(Player(self));
        NormalizeFlat(way);
        const Vec3& view = forward;
        if (Dot(view, way) > MIN_FACING_ANGLE_COSINE__21_unnamed_Flymbee_cpp_) {
            if (ready)
                self->V76(7);
        } else if (ready && x_rand2(0, 1) == 0) {
            self->chargesAgain = 1;
            self->V76(7);
        } else {
            self->V106();
        }
    }
}

// 0x801D1E0C (348 bytes)
void AdvanceAttackMode__8CFlymbeeFf(Creature* self) {
    int lost = 0;
    Creature* player = Player(self);
    if (!IsAttackable(player) || !IsHeld(player))
        lost = 1;
    if (player->InvulnerableTime() > 0.0f || lost) {
        self->value1308 = self->attackTime.Pick();
        if (lost)
            self->V76(1);
    }
    if (self->animationDone)
        self->V76(2);
}

// 0x801D1F68 (560 bytes)
void AdvanceFlankMode__8CFlymbeeFf(Flymbee* self) {
    self->bodyScale = 1.0f;
    if (IgnoreThisTarget__9CCreatureCFRC6CActor(self, Player(self))) {
        self->V111();
    } else if (self->countdown.expired) {
        if (self->chargesAgain) {
            self->chargesAgain = 0;
            self->V106();
            return;
        }
        if (self->charges <= 1) {
            Vec3 way = self->position;
            way -= Player(self)->Position();
            Vec3 forward = ForwardInWorld__6CActorCFv(Player(self));
            NormalizeFlat(way);
            const Vec3& view = forward;
            if (Dot(view, way) > MIN_FACING_ANGLE_COSINE__21_unnamed_Flymbee_cpp_) {
                self->V76(0);
                self->V76(7);
                return;
            }
        }
        if (self->V144(1.0f))
            self->V106();
        else
            self->V76(4);
    } else {
        FlankTarget__9CCreatureFv(self);
    }
}

// 0x801D2198 (492 bytes)
void AdvanceEvadeMode__8CFlymbeeFf(Flymbee* self) {
    Creature* target = static_cast<Creature*>(TargetActor(self->target1312));
    self->bodyScale = 1.0f;
    if (!target || IgnoreThisTarget__9CCreatureCFRC6CActor(self, target)) {
        self->V111();
    } else if (self->countdown.expired) {
        self->V76(4);
    } else if (target->InvulnerableTime() > 0.0f && self->state4096) {
        self->V109();
    } else if (!self->stopped && distance(self->position.y - target->position.y) < 3.25f) {
        Vec3 velocity;
        Vec3 backward = BackwardInWorld__6CActorCFv(self);
        velocity.x = backward.x * 5.0f;
        velocity.y = 5.0f;
        velocity.z = backward.z * 5.0f;
        if (!self->physics)
            AddPhysics__6CActorFv(self);
        self->physics->velocity = velocity;
    } else {
        if (!self->physics)
            AddPhysics__6CActorFv(self);
        Vec3& velocity = self->physics->velocity;
        velocity.x = velocity.y = velocity.z = 0.0f;
        fn_801D3518(&self->target, 0);
        self->stopped = 1;
    }
}
}
