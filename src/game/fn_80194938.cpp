// Vexx (GJXP51) - Span Area 1: PoleIdleSetup__13CPlayerObjectFR6CActor
// Address: 0x80194938 - 0x8019499C (size 0x64)
// Symbol: PoleIdleSetup__13CPlayerObjectFR6CActor (PoleIdleSetup__13CPlayerObjectFR6CActor)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CD58;

}

void CPlayerObject::PoleIdleSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_physics == 0) {
        self->AddPhysics();
    }
    CBasicPhysics* p = self->m_physics;
    float c = lbl_8027CD58;
    float* a = &p->m_velocity.x;
    float* b = &self->m_movement.x;
    a[2] = c;
    a[1] = c;
    a[0] = c;
    b[2] = c;
    b[1] = c;
    b[0] = c;
}
