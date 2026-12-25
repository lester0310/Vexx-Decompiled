#include "game/player.hpp"

void CPlayerObject::JumpCarryingActorSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CBasicPhysics* physics = self->m_physics;
    self->unknown2668 = 3;
    if (physics == 0) {
        self->AddPhysics();
    }
    self->m_physics->m_velocity.y = self->m_parameters.fJumpCarryingActorInitialYVelocity;
}
