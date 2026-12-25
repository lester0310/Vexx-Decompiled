// Vexx (GJXP51) - Creatures: choice of a free direction
// Range: 0x801CA1F4 - 0x801CA6A8 (1204 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x802840B0-0x802840BC, so the constants must stay literals.
#include "game/enemies_contact.hpp"

extern "C" {
// 0x801CA1F4 (1204 bytes)
// Looks for a free way around: to the right, back or to the left, the one that leads best to the target.
int FindBestDirectionToMove__9CCreatureFR7vector3(Creature* self, Vec3& result) {
    if (!sym_CGeneralAi_CTarget_operator(&self->target) && !Prey(self))
        return 0;
    const Vec3& goal = Prey(self) ? Prey(self)->Position() : Position__Q210CGeneralAi7CTargetCFv(&self->target);
    FreeWay ways[3];
    int side;    // a variable: retail computes the places of the results from the first one
    Vec3 from = self->Position();
    from.y += self->animation->value36;
    Collision collision;
    side = 0;
    {
        Vec3 way = RightwardInWorld__6CActorCFv(self);
        NormalizeWay(way);
        ways[side].direction = way;
        way *= 2.0f;
        ways[side].blocked = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->level, collision, self, self->collisionKinds, from, way, 0.0f);
    }
    side = 1;
    {
        Vec3 way = BackwardInWorld__6CActorCFv(self);
        NormalizeWay(way);
        ways[side].direction = way;
        way *= 2.0f;
        ways[side].blocked = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->level, collision, self, self->collisionKinds, from, way, 0.0f);
    }
    side = 2;
    {
        Vec3 way = LeftwardInWorld__6CActorCFv(self);
        NormalizeWay(way);
        ways[side].direction = way;
        way *= 2.0f;
        ways[side].blocked = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->level, collision, self, self->collisionKinds, from, way, 0.0f);
    }
    Vec3 way = goal;
    way.SubtractFlat(self->Position());
    NormalizeOnly(way);
    float bestCosine = -1.0f;
    int i = 0;
    int best = -1;
    for (; i < 3; i++) {
        if (!ways[i].blocked) {
            float cosine = Dot(ways[i].direction, way);
            if (cosine > bestCosine) {
                bestCosine = cosine;
                best = i;
            }
        }
    }
    if (best >= 0) {
        result = ways[best].direction;
        return 1;
    }
    return 0;
}
}
