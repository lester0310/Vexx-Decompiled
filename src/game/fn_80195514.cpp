

#include "game/player.hpp"

extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
extern const float lbl_8027CDA0;

}

void CPlayerObject::WallKnockbackSetup(CActor& actor) {
    CPlayerObject* p = static_cast<CPlayerObject*>(&actor);
    float a = fPLAYER_MAX_STEP_HEIGHT;
    p->SetStepping(1, a, a);
    if (p->m_physics == 0)
        p->AddPhysics();
    float* phys =&p->m_physics->m_velocity.x;
    float z = lbl_8027CDA0;
    phys[2] = z;
    phys[1] = z;
    phys[0] = z;
    vector3 scaled;
    vector3 back = p->BackwardInWorld();
    float factor = p->m_parameters.fWallKnockbackInitialZVelocity;
    scaled.x = back.x * factor;
    scaled.y = back.y * factor;
    scaled.z = back.z * factor;
    p->SetVelocityOverride(scaled, p->m_parameters.fWallKnockbackTimeToDecelerate, 1);
}
