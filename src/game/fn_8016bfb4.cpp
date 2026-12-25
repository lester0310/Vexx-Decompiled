// Vexx (GJXP51) - Span Area 1: fn_8016bfb4
// Address: 0x8016BFB4 - 0x8016C218 (size 0x264)
// Symbol: JogAdvance__13CPlayerObjectFR6CActorf

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A0A4; // 0.0f
extern const float lbl_8027A0A8; // 1.0f
extern const float lbl_8027A0AC; // 2.35619f
extern const float lbl_8027A0B0; // 0.0174533f
extern const float lbl_8027A0B4; // 3.0f

float x_ModAngle2__Ff(float);

static inline void applyTurn(CPlayerObject* self, float turnStep) {
    float maxTurn = turnStep;
    if (self->m_yawStep != lbl_8027A0A4) {
        radian3 rot = self->m_rotation.Angles();
        float yaw = rot.y;
        float& step = self->m_yawStep;
        float diff = x_ModAngle2__Ff(step);
        step = diff;
        if (maxTurn != lbl_8027A0A4) {
            float absDiff = (diff < lbl_8027A0A4) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A0A4) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                self->m_yawStep = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                self->m_yawStep = lbl_8027A0A4;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        self->SetRotations(rot);
    }
}

}

void CPlayerObject::JogAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CActorMode* state = self->m_mode.Get();
    float progress = state ? state->m_time : lbl_8027A0A4;
    // Keep the threshold load, flag update and next state check in separate groups.
    float threshold = lbl_8027A0A8;
    do {} while (0);
    int ready = progress < threshold ? 0 : 1;
    self->m_interests.m_isActive = ready;

    do {} while (0);
    if (self->unknown2124 == 0) {
        self->Fall(1);
        return;
    }

    self->CalculateDesiredChangeInYawScreenRelative();
    if (self->m_yawStep > lbl_8027A0AC) {
        typedef void (*Virt)(void*, int);
        self->SetMode(224);
        return;
    }

    float turnStep = self->m_parameters.fTurnSpeed * lbl_8027A0B0 * dt;
    applyTurn(self, turnStep);
    self->CalculateUnitForwardAlongGround(1, self->m_groundForward);
    float motion = self->ReduceVelocity(dt);
    float speed = self->CalculateDesiredHorizontalVelocityScale();
    self->m_desiredSpeed = speed;
    float rate = self->CurrentRateOfDeceleration();
    self->m_desiredSpeed = self->m_desiredSpeed * rate;
    self->AccelerateToDesiredHorizontalVelocity(dt, motion);

    if (self->m_desiredSpeed == lbl_8027A0A4 && self->m_horizontalSpeed > lbl_8027A0B4) {
        typedef void (*Virt)(void*, int);
        self->SetMode(224);
        return;
    }

    int res = self->DetermineCurrentWalkMode();
    CActorMode* current = self->m_mode.Get();
    int curState = current ? current->m_current : 0;
    if (res != curState) {
        typedef void (*Virt)(void*, int);
        self->SetMode(res);
    }
}
