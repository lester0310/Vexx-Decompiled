// Vexx (GJXP51) - Projectile that flies straight at the player
// Range: 0x801CFEC8 - 0x801D0048 (384 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x802845D0-0x802845E0, so the constants must stay literals.
#include "game/enemies_projectile_enemies.hpp"

extern "C" {
// 0x801CFEC8 (384 bytes)
void HandleSpawnedActor__13CFlemblossom2FR6CActor(Creature* self, Projectile* projectile) {
    const float speed = 15.0f;
    HandleSpawnedActor__6CActorFR6CActor(self, projectile);
    SetPosition__6CActorFRC7vector3(projectile, self->Position());
    Vec3 direction = Player(self)->position;
    direction.SubtractFlat(self->Position());
    NormalizeOnly(direction);
    SetPosition__6CActorFRC7vector3(projectile, Vec3(self->Position().x + direction.x, self->Position().y + 0.75f, self->Position().z + direction.z));
    direction *= speed;
    SetVelocity(projectile, direction);
}
}
