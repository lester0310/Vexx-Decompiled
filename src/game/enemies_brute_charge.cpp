// Vexx (GJXP51) - Brute: damage and charge at the player
// Range: 0x801D6128 - 0x801D68E8 (1984 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x80285030-0x80285070 and .bss 0x8031EC1C-0x8031EC24, so the constants must stay literals.
#include "game/enemies_brutes.hpp"

extern "C" {
void HandleCollisionWithPlayer__9CCreatureFR6CActorRC10CCollision(Creature*, Attacker*);
// 0x801D6128 (536 bytes)
void HandleCollisionWithPlayer__6CKrunkFR6CActorRC10CCollision(Creature* self, Attacker* player) {
    if (self->ModeId() != 5) {
        HandleCollisionWithPlayer__9CCreatureFR6CActorRC10CCollision(self, player);
    } else if (player->bounceKind == 2) {
        self->dying = 1;
        SetHealth__6CActorFfii(self, 1, 1, 0.0f);
    } else {
        Vec3 way = reinterpret_cast<ActorBase*>(player)->position;
        way.SubtractFlat(self->position);
        if (!NormalizeOnly(way))
            way.Set(1.0f, 0.0f, 0.0f);
        if (Dot(way, ForwardInWorld__6CActorCFv(self)) >= 0.7f) {
            BounceAndDamage__9CCreatureFR6CActor(self, player);
            self->value1308 = self->attackTime.Pick();
            self->V76(12);
        }
    }
}

// 0x801D6340 (552 bytes)
void AdvanceApproachMode__6CKrunkFf(Creature* self, float time) {
    self->bodyScale = 1.0f;
    if (FlatDistanceSquared(self, Player(self)) < self->reach864 * self->reach864) {
        static float minimumCosine = x_cos__Ff(1.0471976f);
        Vec3 forward = ForwardInWorld__6CActorCFv(self);
        Vec3 way = Player(self)->position;
        way -= self->Position();
        NormalizeFlat(forward);
        NormalizeFlat(way);
        if (Dot(forward, way) > minimumCosine) {
            self->V76(5);
            return;
        }
    }
    AdvanceApproachMode__9CCreatureFf(self, time);
}

// 0x801D6568 (424 bytes)
void EnterAttackMode__6CKrunkFv(Creature* self) {
    Vec3 way = Player(self)->position;
    way -= self->Position();
    Normalize(way);
    const float beyond = 3.5f;
    Vec3 point(way.x * beyond + Player(self)->position.x, Player(self)->Position().y, way.z * beyond + Player(self)->position.z);
    AimAt(self, point);
}

// 0x801D6710 (472 bytes)
void AdvanceAttackMode__6CKrunkFf(Creature* self) {
    if (!IsAttackable(Player(self))) {
        self->V76(1);
        return;
    }
    self->bodyScale = 1.0f;
    if (HasReachedMoveTarget__10CGeneralAiCFf(self, lbl_802831A4)) {
        Vec3 forward = ForwardInWorld__6CActorCFv(self);
        Vec3 way = Player(self)->position;
        forward.y = 0.0f;
        way.SubtractFlat(self->position);
        float angle = AngleBetween(forward, way);
        int mode = 5;
        if (angle > 0.87266463f)
            mode = 12;
        self->V76(mode);
    }
}
}
