// MATCHING
// Vexx (GJXP51) - Span Area 1: ClimbLeapFallAdvance__13CPlayerObjectFR6CActorf
// Address: 0x80189048 - 0x80189190 (size 0x148)
// Symbol: ClimbLeapFallAdvance__13CPlayerObjectFR6CActorf (ClimbLeapFallAdvance__13CPlayerObjectFR6CActorf)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C304;
extern const float lbl_8027C308;
extern const float fPLAYER_CLIMBING_LEAP_FALL_DELAY;

int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);

static inline void CallUpdate(CPlayerObject* self, int mode) {
    self->SetMode(mode);
}

}

void CPlayerObject::ClimbLeapFallAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->CalculateAirborneMovement(dt, 1);

    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self->unknown1328, 0) == 0) {
        float zero = lbl_8027C304;
        self->m_cliffGrabDelay = zero;
        if (self->AttemptCliffGrab() == 0) {
            float val = self->m_climb.m_leapTimer;
            if (val <= zero) {
                self->Fall(1);
            } else {
                self->m_climb.m_leapTimer = val - dt;
            }
        }
    }

    if (self->LeapFindAndHugWall() != 0) {
        self->m_climb.m_leapTimer = fPLAYER_CLIMBING_LEAP_FALL_DELAY;
    }

    if (self->JinxCanStandHere(lbl_8027C304) != 0) {
        self->m_oldParts |= 2;
        float turn = lbl_8027C308;
        self->m_rotation.EditAngles().y += turn;
        CallUpdate(self, 1);
    }
}
