// Vexx (GJXP51) - Span Area 1: fn_801992fc
// Address: 0x801992FC - 0x8019938C (size 0x90)
// Symbol: SlopeSlideSetup__13CPlayerObjectFR6CActor (SlopeSlideSetup__13CPlayerObjectFR6CActor)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF9C;

float x_sqrt__Ff(float);

}

void CPlayerObject::SlopeSlideSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CBasicPhysics* phys = self->m_physics;
    const vector3* v = (phys != 0) ? &phys->m_velocity : &CActor::m_ZeroVector;
    float len = x_sqrt__Ff(v->x * v->x + v->y * v->y + v->z * v->z);
    float zero = lbl_8027CF9C;
    self->unknown3368 = len;
    self->unknown3364 = zero;
    CBasicPhysics* p276 = self->m_physics;
    p276->m_maximumSpeed = self->m_parameters.fMaxSpeed;
    self->unknown14456 = zero;
    self->unknown14412 = 1;
    self->unknown14404 = 1;
    self->unknown14416[0] = self->m_parameters.unknown1164[1];
}
