

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A340; // 0.0174533f (deg2rad)
extern const float lbl_8027A344; // 1.0f

void fn_801934FC(CPlayerObject* self, float angle);

}

void CPlayerObject::WalkCarryingActorAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_carried == 0) {
        self->m_privateSettings &= ~0x01000000U;
        self->SetMode(1);
        return;
    }

    self->CalculateDesiredChangeInYawScreenRelative();
    fn_801934FC(self, (self->m_parameters.fTurnSpeed * lbl_8027A340) * dt);
    self->CalculateUnitForwardAlongGround(0, self->m_groundForward);
    float f31 = self->ReduceVelocity(dt);
    self->m_desiredSpeed = self->CalculateDesiredHorizontalVelocityScale();
    self->m_desiredSpeed *= self->CurrentRateOfDeceleration();
    self->AccelerateToDesiredHorizontalVelocity(dt, f31);

    if (self->unknown2124 == 0) {
        self->Fall(0);
        return;
    }

    float speed = self->m_desiredSpeed;
    float minSpeed = self->m_parameters.unknown1112;
    if (speed < minSpeed) {
        self->SetMode(8);
        return;
    }

    float ratio = (speed - minSpeed) / (self->m_parameters.fMaxHVelocityWalkingCarryingActor - minSpeed);
    float mult = (ratio <= lbl_8027A344) ? ratio : lbl_8027A344;
    ((CActor*)self)->SetAnimationMultiplier(mult, 1);
    self->SetCarriedActorPositionRotation();
}
