// Vexx (GJXP51) - Electricute: is the player between the two?
// Range: 0x801C1AE8 - 0x801C1C78 (400 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80282EF4-0x80282EF8, so the constants must stay literals.
#include "game/enemies_electricute.hpp"

extern "C" {
// 0x801C1AE8 (400 bytes)
int fn_801C1AE8(Electricute* self) {
    Vec3 middle = self->Position();
    middle += __rf__17safe_ptrCFv(&self->partner)->Position();
    middle *= 0.5f;
    if (SquaredDistance(middle, Player(self)->Position()) > lbl_8031EB88)
        return 0;
    Vec3 way = __rf__17safe_ptrCFv(&self->partner)->Position();
    way -= self->Position();
    Collision collision;
    return FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        self->level, collision, 0, 8, self->Position(), way, 0.5f);
}
}
