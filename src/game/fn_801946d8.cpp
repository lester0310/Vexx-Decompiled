// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CD48;

}

void CPlayerObject::WaterBurstLeapAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->CalculateAirborneMovement(time, 0);
    CBasicPhysics* phys = self->m_physics;
    const vector3* vel = (phys != 0) ? &phys->m_velocity : &CActor::m_ZeroVector;
    if (vel->y <= lbl_8027CD48) {
        self->SetMode(92);
    }
}
