// Vexx (GJXP51) - Span Area 1: fn_80198adc
// Address: 0x80198ADC - 0x80198B50 (size 0x74)
// Symbol: CommonClimbSetup__13CPlayerObjectFv (CommonClimbSetup__13CPlayerObjectFv)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF78;

}

void CPlayerObject::CommonClimbSetup() {
    m_climb.m_isClimbing = 1;
    if (m_physics == 0) {
        AddPhysics();
    }
    CBasicPhysics* phys = m_physics;
    float zero = lbl_8027CF78;
    vector3* svel = &m_movement;
    vector3* pvel = &phys->m_velocity;
    pvel->z = zero;
    pvel->y = zero;
    pvel->x = zero;
    svel->z = zero;
    svel->y = zero;
    svel->x = zero;
    m_movingHand = 2;
}
