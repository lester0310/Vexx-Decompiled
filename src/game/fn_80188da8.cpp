// Vexx (GJXP51) - Span Area 1: fn_80188da8
// Address: 0x80188DA8 - 0x80188EE4 (size 0x13C)
// Symbol: ClimbLeapFallSetup__13CPlayerObjectFR6CActor (ClimbLeapFallSetup__13CPlayerObjectFR6CActor)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C2F8;
extern const float lbl_8027C2FC;

}

void CPlayerObject::ClimbLeapFallSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);

    const vector3* src = &self->m_climb.m_leapVelocity;
    if (self->m_physics == 0) {
        self->AddPhysics();
    }

    CBasicPhysics* physics = self->m_physics;
    vector3* dst = &physics->m_velocity;
    *dst = *src;

    self->unknown14328[0] = 0;
    self->m_climb.m_leapTimer = lbl_8027C2F8;
    self->unknown14336 = lbl_8027C2FC;

    switch (self->m_climb.m_leapDirection) {
    case 0x40000:
    case 0x50000:
    case 0x60000:
        self->PlayAnyModeAnimationFrom(164);
        break;
    case 0x10000:
    case 0x90000:
        self->PlayAnyModeAnimationFrom(167);
        break;
    case 0x20000:
    case 0xA0000:
        self->PlayAnyModeAnimationFrom(170);
        break;
    case 0x80000:
        self->PlayAnyModeAnimationFrom(164);
        break;
    }
}
