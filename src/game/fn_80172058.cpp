// Vexx (GJXP51) - Span Area 1: IdleCarryingActorAdvance__13CPlayerObjectFR6CActorf
// Address: 0x80172058 - 0x80172190 (size 0x138)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A33C;

void fn_801934FC(CPlayerObject* self, float value);

}

void CPlayerObject::IdleCarryingActorAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    // Unused 16-byte local: forces the retail 0x30 frame (stfd f30/f31 + r31).
    float stack_pad[4];
    (void)stack_pad;

    if (self->m_carried == 0) {
        self->m_privateSettings &= ~0x01000000u;
        self->SetMode(1);
        return;
    }

    self->CalculateDesiredChangeInYawScreenRelative();
    fn_801934FC(self, self->m_parameters.fTurnSpeed * lbl_8027A33C * dt);
    self->CalculateUnitForwardAlongGround(0, self->m_groundForward);
    float a = self->ReduceVelocity(dt);
    self->m_desiredSpeed = self->CalculateDesiredHorizontalVelocityScale();
    self->m_desiredSpeed *= self->CurrentRateOfDeceleration();
    self->AccelerateToDesiredHorizontalVelocity(dt, a);
    if (self->m_desiredSpeed > self->m_parameters.unknown1112) {
        self->SetMode(9);
    }
    if (self->unknown2124 == 0) {
        self->Fall(0);
    } else {
        self->SetCarriedActorPositionRotation();
    }
}
