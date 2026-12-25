// Vexx (GJXP51) - Flying enemy: damage, choice of the attack, flight along a curve
// Range: 0x801D05E8 - 0x801D11C0 (3032 bytes, 7 functions)
// Built with -mps-float. Owns .rodata 0x802847C8-0x80284820 and .bss 0x8031EBB4-0x8031EBCC, so the constants must stay literals.
#include "game/enemies_projectile_enemies.hpp"

extern "C" {
// 0x801D05E8 (48 bytes)
void EnterDieMode__13CFlemblossom2Fv(Creature* self) {
    self->settings548 |= 8;
    EnterDieMode__9CCreatureFv(self);
}

// 0x801D0618 (232 bytes)
void HandleCollisionWithPlayer__8CFlopperFR6CActorRC10CCollision(Creature* self, Attacker* player) {
    if (player->bounceKind == 2) {
        self->dying = 1;
        SetHealth__6CActorFfii(self, 1, 1, 0.0f);
    } else {
        const float shortest = 0.15f;
        if (ModeNumber(self) == 19) {
            self->value800 = 0.0f;
            self->value796 = 0.0f;
            BounceAndDamage__9CCreatureFR6CActor(self, player);
            self->value800 = 1.0f;
            self->value796 = 1.0f;
        } else if (ModeNumber(self) == 20 && ModeAge(self) > shortest) {
            BounceAndDamage__9CCreatureFR6CActor(self, player);
        }
    }
}

// 0x801D0700 (1064 bytes)
void AdvanceAttackMode__8CFlopperFf(Creature* self) {
    Creature* player = Player(self);
    SetTargets__10CGeneralAiFRC7vector3(self, player->position);
    self->value1192 = -1.0f;
    if (self->V145(player)) {
        ResetTargets__10CGeneralAiFv(self);
        self->V76(15);
    } else if (!(self->value1308 > 0.0f) && player->InvulnerableTime() < 0.0001f && !player->IsDead()
        && distance(self->Position().y - player->Position().y) <= self->animation->attackHeight) {
        static float farthest = self->animation->attackReach * self->animation->attackReach;
        static float nearest = farthest - 0.5f;
        const float touching = 0.25f;
        const float close = 2.5f;
        float squared = distanceSquared(self->Position(), player->Position());
        if (squared <= farthest) {
            if (squared >= nearest) {
                Vec3 way(player->Position().x - self->Position().x, 0.0f, player->Position().z - self->Position().z);
                float turn = x_MinAngleDiff__Fff(Heading(way) + 3.1415927f, CurrentAngles(self).y);
                if (distance(turn) < 0.3926991f) {
                    ChangeAngles(self).y += turn;
                    self->V76(19);
                }
            } else if (squared <= touching) {
                self->V76(20);
            } else if (squared < close) {
                static float slow = Square(0.1f);
                if (Velocity(player).SquaredLength() < slow && distance(fn_800D5650(self, Player(self))) > 1.0471976f) {
                    self->V76(2);
                    self->value1308 = 0.5f;
                    fn_801D3518(&self->target1312, Player(self));
                }
            }
        }
    }
}

// 0x801D0B28 (480 bytes)
void EnterDiveMode__8CFlopperFv(FlyingEnemy* self) {
    const float time = 0.75f;
    ResetTargets__10CGeneralAiFv(self);
    self->V116();
    SetRendered__6CActorFi(self, 1);
    ChangeAngles(self).x += 0.7853982f;
    Vec3 way = Player(self)->position;
    way -= self->Position();
    Vec3 velocity;
    FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(&velocity, way, time, -Gravity(self) * self->level->gravity);
    SetVelocity(self, velocity);
    self->byte110 = 1;
    self->byte943 = 0;
    self->velocity = Velocity(self);
    self->lastVelocity = self->velocity;
}

// 0x801D0D08 (540 bytes)
void fn_801D0D08(FlyingEnemy* self, float time) {
    float turn = x_MinAngleDiff__Fff(Pitch(self->velocity), Pitch(self->lastVelocity));
    if (distance(turn) > 0.17453292f)
        turn = Approach(0.0f, turn, time);
    ChangeAngles(self).x -= turn;
    self->lastVelocity = self->velocity;
    self->velocity = Velocity(self);
    if (LastContact(self) && LastContact(self)->touching && __opP6CActor__Ct8safe_ptr1Z6CActor(&LastContact(self)->actor) != Player(self))
        self->V76(23);
}

// 0x801D0F24 (324 bytes)
void fn_801D0F24(Creature* self) {
    self->V13(6, self, lbl_802A7DC0);
    ChangeAngles(self).Set(0.0f, 0.0f, 0.0f);
    self->value1308 = self->attackTime.Pick();
    self->byte943 = 1;
    SetRendered__6CActorFi(self, 0);
    self->V117(0.0f);
}

// 0x801D1068 (344 bytes)
void fn_801D1068(Creature* self) {
    const float shortest = 0.2f;
    if (self->ModeTime() > shortest && LastContact(self) && LastContact(self)->touching
        && __opP6CActor__Ct8safe_ptr1Z6CActor(&LastContact(self)->actor) != Player(self)) {
        self->V13(6, self, lbl_802A7DC0);
        self->V76(23);
    } else if (self->animationDone) {
        self->V13(6, self, lbl_802A7DC0);
        self->V76(23);
    }
}
}
