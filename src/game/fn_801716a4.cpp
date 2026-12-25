

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A2FC;
extern const float lbl_8027A300;

float x_ModAngle2__Ff(float angle);

static inline void applyTurn(CPlayerObject* self, float turnStep, float zero) {
    float maxTurn = turnStep;
    if (self->m_yawStep != zero) {
        radian3 rot = self->m_rotation.Angles();
        float yaw = rot.y;
        float& step = self->m_yawStep;
        float diff = x_ModAngle2__Ff(step);
        step = diff;
        if (maxTurn != lbl_8027A2FC) {
            float absDiff = (diff < lbl_8027A2FC) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A2FC) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                self->m_yawStep = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                self->m_yawStep = lbl_8027A2FC;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        self->SetRotations(rot);
    }
}

}

void CPlayerObject::PoleSitAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->KeepOnPoleWhileSittingOnIt() == 0) {
        self->SetMode(1);
        return;
    }

    float zero = lbl_8027A2FC;
    bool bothZero = self->m_stickX == zero && self->m_stickY == zero;
    if (!bothZero) {
        self->CalculateDesiredChangeInYawScreenRelative();
    }

    applyTurn(self, dt * lbl_8027A300, zero);

    float res = self->ComputeRelativeToPoleYaw(self->m_pole);
    self->m_poleYaw = res;

    if (self->m_animationMode == 174 && self->m_animationHasEnded != 0) {
        self->m_animationMode = 80;
        self->PlayAnyModeAnimation();
    }
}
