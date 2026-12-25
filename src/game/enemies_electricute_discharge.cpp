// Vexx (GJXP51) - Electricute: is the player between the two?
// Range: 0x801C1AE8 - 0x801C1C78 (400 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80282EF4-0x80282EF8, so the constants must stay literals.
#include "game/enemies_electricute.hpp"

// INFERRED: the name. As SquaredDistance, but every difference is written twice; retail's order of the subtractions needs that.
inline float DistanceSquared(const Vec3& a, const Vec3& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
}

extern "C" {
// 0x801C1AE8 (400 bytes)
int LightningCollidedWithPlayer__9CBlastBugCFv(Electricute* self) {
    Vec3 middle = self->Position();
    middle += __rf__17safe_ptrCFv(&self->partner)->Position();
    middle *= 0.5f;
    if (DistanceSquared(middle, Player(self)->Position()) > LIGHTNING_DAMAGE_RADIUS_SQRD__22_unnamed_BlastBug_cpp_)
        return 0;
    Vec3 way = __rf__17safe_ptrCFv(&self->partner)->Position();
    way -= self->Position();
    Collision collision;
    return FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        self->level, collision, 0, 8, self->Position(), way, 0.5f);
}
}
