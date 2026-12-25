// Vexx (GJXP51) - Flemblossom 2: its projectile flies straight at the player
// Range: 0x801CFEC8 - 0x801D0048 (384 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x802845D0-0x802845E0, so the constants must stay literals.
#include "game/creature_species.hpp"

// 0x801CFEC8 (384 bytes)
void CFlemblossom2::HandleSpawnedActor(CActor& projectile) {
    const float speed = 15.0f;
    CActor::HandleSpawnedActor(projectile);
    projectile.SetPosition(Position());
    vector3 direction = Player(this)->m_position;
    SubtractFlat(direction, Position());
    NormalizeOnly(direction);
    projectile.SetPosition(vector3(Position().x + direction.x, Position().y + 0.75f, Position().z + direction.z));
    direction *= speed;
    SetVelocity(&projectile, direction);
}
