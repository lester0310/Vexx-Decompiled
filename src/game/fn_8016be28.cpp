#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A094; // 0.0f
extern const float lbl_8027A098; // 1.0f
extern const float lbl_8027A09C; // 0.0174533f
extern const float lbl_8027A0A0; // 3.0f

void fn_801934FC(CPlayerObject* self, float angle);

}

void CPlayerObject::WalkAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CActorMode* mode = self->m_mode.Get();
    float modeTime = (mode != 0) ? mode->m_time : lbl_8027A094;
    self->m_interests.m_isActive = (modeTime < lbl_8027A098) ? 0 : 1;

    if (self->unknown2124 == 0) {
        self->Fall(1);
        return;
    }

    self->CalculateDesiredChangeInYawScreenRelative();
    fn_801934FC(self, (self->m_parameters.fTurnSpeed * lbl_8027A09C) * dt);
    self->CalculateUnitForwardAlongGround(0, self->m_groundForward);

    float f31 = self->ReduceVelocity(dt);
    self->m_desiredSpeed = self->CalculateDesiredHorizontalVelocityScale();
    self->m_desiredSpeed *= self->CurrentRateOfDeceleration();
    self->AccelerateToDesiredHorizontalVelocity(dt, f31);

    if (self->m_desiredSpeed == lbl_8027A094 && self->m_horizontalSpeed > lbl_8027A0A0) {
        char* vt = *(char**)(self + 0x260);
        self->SetMode(224);
        return;
    }

    int nextState = self->DetermineCurrentWalkMode();
    CActorMode* pMode = self->m_mode.Get();
    int curState = (pMode != 0) ? pMode->m_current : 0;
    if (nextState != curState) {
        char* vt = *(char**)(self + 0x260);
        self->SetMode(nextState);
    }
}

extern "C" {
}
