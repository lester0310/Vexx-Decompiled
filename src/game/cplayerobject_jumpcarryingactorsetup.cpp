#include "game/player.hpp"

void CPlayerObject::JumpCarryingActorSetup() {
    CBasicPhysics* physics = m_physics;
    unknown2668 = 3;
    if (physics == 0) {
        AddPhysics();
    }
    m_physics->m_velocity.y = m_parameters.fJumpCarryingActorInitialYVelocity;
}
