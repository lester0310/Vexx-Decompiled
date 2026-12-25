// Vexx (GJXP51) - Enemy that clings to the player: update
// Range: 0x801D4A14 - 0x801D4E28 (1044 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80284DE0-0x80284DEC, so the constants must stay literals.
#include "game/enemies_goobeast.hpp"

extern "C" {
// 0x801D4A14 (1044 bytes)
// Clings to the player when it is near enough, and lets go when the two get apart.
void Update__11CHobbleTrodFf(Clinger* self, float time) {
    if (!fn_801CD7E8(self))
        return;
    if (!self->waits)
        self->value1308 = 0.0f;
    Creature* player = Player(self);
    if (IsEmpty(self->joint)) {
        if (IsOnWaterSurface__13CPlayerObjectCFv(player) || !IsAttackable(player)) {
            if (self->ModeId() != 1)
                self->V76(1);
        } else if (!player->IsDead() && self->ModeId() != 9 && !(self->value1308 > 0.0f)
                   && distanceSquared(self->Position(), player->Position()) < self->value148 * lbl_8031EC00) {
            self->V13(6, self, lbl_802A7DD4);
            player->V54(self, 5, 0, 0);
            link__t8safe_ptr1Z6CActorP6CActor(&self->joint, FindFirstInstance__10CLightningFPC6CActor(self));
            self->V76(1);
            self->waits = 0;
            self->clingTime = 0.0f;
        }
    } else if (player->ModeId() != 41) {
        if (!IsAttackable(player) || IsOnWaterSurface__13CPlayerObjectCFv(player) || player->IsDead() || distanceSquared(self->Position(), player->Position()) > lbl_8031EC10) {
            BreakHoldOnPlayer__11CHobbleTrodFv(self);
        } else {
            self->clingTime += time;
            if (self->clingTime > 1.0f) {
                Vec3 way = player->Position();
                way -= self->Position();
                Vec3 from = self->Position();
                from.y += 0.5f;
                Collision collision;
                if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->level, collision, self, 2, from, way, 0.0f))
                    BreakHoldOnPlayer__11CHobbleTrodFv(self);
            }
        }
    }
    MoveTowardsTarget__9CCreatureFf(self, time);
    self->V122(time);
    Update__9CCreatureFf(self, time);
    if (IsSet(self->joint))
        AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}
}
