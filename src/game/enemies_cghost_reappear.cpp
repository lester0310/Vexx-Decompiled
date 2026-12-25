// Vexx (GJXP51) - Ghost: comes back at a free place around the player
// Range: 0x801E17C4 - 0x801E1B98 (980 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x802864E8-0x802864FC, so the constants must stay literals.
#include "game/enemies_creature_modes.hpp"

struct Collision { int words[26]; };

extern "C" {
// 0x801E17C4 (980 bytes)
void AdvancePatrolMode__6CGhostFf(Creature* self) {
    const float shortest = 0.0001f;
    ResetTargets__10CGeneralAiFv(self);
    SetAlpha__6CActorFf(self, 0.0f);
    Creature* target = Player__6CLevelCFi(self->level, 0);
    if (self->countdown.expired != 0 && !(self->value1308 > 0.0f) && target->InvulnerableTime() < shortest) {
        if (IsOutsidePatrolRange__9CCreatureCFRC7vector3(self, self->position))
            SetPosition__6CActorFRC7vector3(self, self->origin);
        if (!IgnoreThisTarget__9CCreatureCFRC6CActor(self, Player__6CLevelCFi(self->level, 0))) {
            ActorBase* camera = Camera__6CLevelCFi(self->level, 0);
            Vec3 forward = ForwardInWorld__6CActorCFv(camera);
            float reach = self->reach864;
            Creature* player = Player__6CLevelCFi(self->level, 0);
            Collision collision;
            Vec3 place = forward;
            place *= reach;
            if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                    self->level, collision, camera, 2, player->position, place, 0.1f)) {
                place = forward;
                place.RotateY(0.7853982f);
                place *= reach;
                if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                        self->level, collision, camera, 2, player->position, place, 0.1f)) {
                    place = forward;
                    place.RotateY(-0.7853982f);
                    place *= reach;
                    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                            self->level, collision, camera, 2, player->position, place, 0.1f))
                        return;
                }
            }
            self->V131();
            place += player->position;
            const Vec3& origin = self->origin;
            float highest = origin.y + (self->range.heightScale * fn_801CC9C4(self) + self->range.height);
            float lowest = origin.y - (self->range.heightScale * fn_801CC9C4(self) + self->range.height);
            if (place.y > highest)
                place.y = highest;
            if (place.y < lowest)
                place.y = lowest;
            SetPosition__6CActorFRC7vector3(self, place);
            self->flags50 |= 2;
            self->rotation.Angles().y += fn_800D55A0(self, player->position);
            self->V13(6, self, lbl_802A7E1C);
        }
    }
}
}
