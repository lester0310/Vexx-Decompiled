// Vexx (GJXP51) - Creatures: choice of a free direction
// Range: 0x801CA1F4 - 0x801CA6A8 (1204 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x802840B0-0x802840BC, so the constants must stay literals.
#include "game/enemies_contact.hpp"

extern "C" {
// 0x801CA1F4 (1204 bytes)
// Looks for a free way around: to the right, back or to the left, the one that leads best to the target.
int fn_801CA1F4(Creature* self, Vec3& result) {
    if (!sym_CGeneralAi_CTarget_operator(&self->target) && !Prey(self))
        return 0;
    const Vec3& goal = Prey(self) ? Prey(self)->Position() : fn_801D345C(&self->target);
    FreeWay ways[3];
    Vec3 from = self->Position();
    from.y += self->animation->value36;
    Collision collision;
    {
        Vec3 way = RightwardInWorld__6CActorCFv(self);
        NormalizeWay(way);
        ways[0].direction = way;
        way *= 2.0f;
        ways[0].blocked = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->level, collision, self, self->collisionKinds, from, way, 0.0f);
    }
    {
        Vec3 way = BackwardInWorld__6CActorCFv(self);
        NormalizeWay(way);
        ways[1].direction = way;
        way *= 2.0f;
        ways[1].blocked = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->level, collision, self, self->collisionKinds, from, way, 0.0f);
    }
    {
        Vec3 way = LeftwardInWorld__6CActorCFv(self);
        NormalizeWay(way);
        ways[2].direction = way;
        way *= 2.0f;
        ways[2].blocked = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->level, collision, self, self->collisionKinds, from, way, 0.0f);
    }
    Vec3 way = goal;
    way.SubtractFlat(self->Position());
    NormalizeOnly(way);
    int best = -1;
    float bestCosine = -1.0f;
    for (int i = 0; i < 3; i++) {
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
