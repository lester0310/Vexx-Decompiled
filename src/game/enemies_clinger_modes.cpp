// Vexx (GJXP51) - Enemy that clings to the player: modes
// Range: 0x801D4E28 - 0x801D5494 (1644 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x80284DFC-0x80284E18 and .bss 0x8031EBE8-0x8031EBF8, so the constants must stay literals.
#include "game/enemies_goobeast.hpp"

extern "C" {
// 0x801D4E28 (176 bytes)
// Is something behind it? INFERRED from the call with the backward direction.
int CheckForBackToCliff__11CHobbleTrodCFv(Creature* self) {
    const float step = 0.2f;
    static float reach = self->animation->value40;
    static float height = self->animation->value36;
    Vec3 back = BackwardInWorld__6CActorCFv(self);
    return CliffCheckSphereCast__9CCreatureCFRC7vector3ffff(self, back, reach, step, height, 0.0f);
}

// 0x801D4ED8 (356 bytes)
void AdvanceIdleMode__11CHobbleTrodFf(Clinger* self) {
    Creature* player = Player(self);
    fn_801D3518(&self->target1368, player);
    fn_801D3518(&self->target, 0);
    if (!IgnoreThisTarget__9CCreatureCFRC6CActor(self, Player(self)) && !player->IsDead() && (self->joint.words[2] || !self->V143(&player->Position()))) {
        float square = FlatDistanceSquared(self, player);
        if (square > DISTANCE_SQRD_TO_APPROACH__24_unnamed_HobbleTrod_cpp_) {
            self->V76(4);
        } else if (square < DISTANCE_SQRD_TO_EVADE__24_unnamed_HobbleTrod_cpp_) {
            self->blocked = CheckForBackToCliff__11CHobbleTrodCFv(self);
            if (!self->blocked)
                self->V76(6);
        }
    }
}

// 0x801D503C (780 bytes)
// Backs away from the player.
void AdvanceEvadeMode__11CHobbleTrodFf(Clinger* self) {
    if (self->blocked || FlatDistanceSquared(self, Player(self)) > MIN_SAFE_DISTANCE_SQRD__24_unnamed_HobbleTrod_cpp_) {
        if (self->animationDone)
            self->V76(1);
    } else if (self->animationDone) {
        self->V76(0);
        self->V76(6);
    } else {
        self->blocked = CheckForBackToCliff__11CHobbleTrodCFv(self);
        if (!self->blocked) {
            self->bodyScale = 1.0f;
            float near = DISTANCE_SQRD_TO_EVADE__24_unnamed_HobbleTrod_cpp_;
            if (ActorDistanceSquared(self, Player(self)) < Square(near)) {
                Vec3 away = self->Position();
                away -= Player(self)->Position();
                Vec3 direction = Normalized(away);
                if (Dot(Velocity(self), away) < 1.0f) {
                    if (!self->physics)
                        AddPhysics__6CActorFv(self);
                    self->physics->velocity += away * (1.0f - Dot(self->physics->velocity, away));
                }
                fn_801D3518(&self->target, 0);
            }
        }
    }
}

// 0x801D5348 (332 bytes)
void AdvanceApproachMode__11CHobbleTrodFf(Clinger* self) {
    if (!self->animationDone)
        return;
    int mode = 4;
    if (!self->joint.words[2] && self->V143(&Player(self)->Position()) && self->V145(Player(self))) {
        mode = 1;
    } else {
        self->bodyScale = 1.0f;
        if (self->blocked || FlatDistanceSquared(self, Player(self)) < MIN_SAFE_DISTANCE_SQRD__24_unnamed_HobbleTrod_cpp_)
            mode = 1;
    }
    if (mode == 4)
        self->V76(0);
    self->V76(mode);
}
}
