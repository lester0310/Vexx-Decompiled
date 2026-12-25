// Vexx (GJXP51) - Rex: jump on the player
// Range: 0x801DA364 - 0x801DAAB0 (1868 bytes, 6 functions)
// Built with -mps-float. Owns .rodata 0x80285760-0x80285784 and .bss 0x8031EC5C-0x8031EC6C, so the constants must stay literals.
#include "game/enemies_rex.hpp"

extern "C" {
void HandleCollisionToActor__9CCreatureFR6CActorR10CCollisionR18CCollisionResponse(Creature*, DamageInfo*, int, int);
// 0x801DA364 (84 bytes)
void AdvanceStunnedMode__4CRexFf(Creature* self) {
    AdvanceStunnedMode__9CCreatureFf(self);
    if (self->animationDone)
        self->V76(19);
}

// 0x801DA3B8 (44 bytes)
void fn_801DA3B8() {
    fn_801D9D84(1, 0xFFFF);
}

// 0x801DA3E4 (356 bytes)
void HandleCollisionToActor__17CBaseShadowWraithFR6CActorR10CCollisionR18CCollisionResponse(Creature* self, DamageInfo* damage, int part, int last) {
    const float soonest = 0.1f;
    HandleCollisionToActor__9CCreatureFR6CActorR10CCollisionR18CCollisionResponse(self, damage, part, last);
    if (IsStrike(damage) && ModeNumber(self) == 5 && ModeAge(self) > soonest && (DetermineCollisionStatus__6CActorFRC6CActorRC6CActorRC10CCollision(self, self, damage, part) & 1)) {
        if (Player(self)->InvulnerableTime() > 0.0f || Player(self)->IsDead())
            self->V212();
        else
            self->V137();
    }
}

// 0x801DA548 (548 bytes)
int AttemptToAttackActor__17CBaseShadowWraithFP6CActor(Rex* self, Creature* player) {
    static float farthest = Square(self->animation->attackReach);
    static const float minimumCosine = x_cos__Ff(0.3926991f);
    if (FlatDistanceSquared(self, player) <= farthest) {
        Vec3 forward = ForwardInWorld__6CActorCFv(self);
        Vec3 way = player->position;
        way -= self->Position();
        NormalizeFlat(forward);
        NormalizeFlat(way);
        if (Dot(forward, way) >= minimumCosine) {
            self->prey = player;
            return self->V76(5);
        }
    }
    return 0;
}

// 0x801DA76C (464 bytes)
void EnterAttackMode__17CBaseShadowWraithFv(Rex* self) {
    const float farthest = 2.0f;
    const float time = 0.65f;
    float gravity = -Gravity(self) * self->level->gravity;
    Creature* prey = self->prey;
    float height;
    if (self->climbs && distance(self->Position().y - prey->Position().y) > farthest)
        height = self->Position().y + self->animation->attackHeight;
    else
        height = prey->Position().y;
    Vec3 way(prey->Position().x, height, prey->Position().z);
    way -= self->Position();
    Vec3 velocity;
    FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(&velocity, way, time, gravity);
    SetVelocity(self, velocity);
    self->velocity = Velocity(self);
    self->lastVelocity = self->velocity;
    SetSolid(self, 0);
    UseGroundInfo__6CActorFi(self, 1);
    self->collisionKinds &= ~0x103;
    self->collisionMask |= 0x103;
    ResetTargets__10CGeneralAiFv(self);
    self->prey = 0;
}

// 0x801DA93C (372 bytes)
void AdvanceAttackMode__17CBaseShadowWraithFf(Rex* self, float time) {
    ResetTargets__10CGeneralAiFv(self);
    float turn = x_MinAngleDiff__Fff(Pitch(self->velocity), Pitch(self->lastVelocity));
    float step = StepTo(0.0f, turn, time);
    ChangeAngles(self).x -= step;
    self->lastVelocity = self->velocity;
    self->velocity = Velocity(self);
}
}
