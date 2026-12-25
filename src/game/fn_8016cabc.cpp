// Vexx (GJXP51) - Span Area 1: fn_8016cabc
// Address: 0x8016CABC - 0x8016CD20 (size 0x264)
// Symbol: TurnBodyInFirstPersonMode__13CPlayerObjectFf

#include "game/player.hpp"

extern "C" {
extern const float lbl_8026D6B8; // 0.0166667f
extern const float lbl_8027A0F0; // 0.261799f
extern const float lbl_8027A0F4; // 0.0f
extern const float lbl_8027A0F8; // 0.0872665f
extern const float lbl_8027A0FC; // 2.87979f
extern const float lbl_8027A100; // 0.0174533f
extern const float lbl_8027A104; // 1.0f
extern const float lbl_8027A108; // 0.1f

float x_ModAngle2__Ff(float);
void FloatBlend__FffRffi(float* val, int ticks, float current, float target, float rate);

}

void CPlayerObject::TurnBodyInFirstPersonMode(float dt) {

    float deltaAngle = x_ModAngle2__Ff(m_lookYaw - m_rotation.Angles().y);

    // The two single-pass blocks keep deltaAngle in f31 across the smoothing call.
    bool shouldTurn = false;
    if (m_bodyIsTurning != 0) {
        shouldTurn = true;
    } else {
        do {
            float absDiff = (deltaAngle < lbl_8027A0F4) ? -deltaAngle : deltaAngle;
            if (absDiff >= lbl_8027A0F8 || m_firstPersonIsOff != 0) {
                shouldTurn = true;
            }
        } while (0);
    }

    if (shouldTurn) {
        float speedRatio;
        do {
            if (m_firstPersonIsOff == 0) {
                float absDiff = (deltaAngle < lbl_8027A0F4) ? -deltaAngle : deltaAngle;
                speedRatio = absDiff / (m_parameters.fYawOffsetMax * lbl_8027A100);
            } else {
                speedRatio = lbl_8027A104;
            }
        } while (0);

        int ticks = (int)(dt / lbl_8026D6B8);
        FloatBlend__FffRffi(&unknown3452, ticks, unknown3452,
                    speedRatio * lbl_8027A0FC + lbl_8027A0F0, lbl_8027A108);

        float rotStep = lbl_8027A0F4;
        float zero = rotStep;
        float step = unknown3452 * dt;
        float absDiff = (deltaAngle < zero) ? -deltaAngle : deltaAngle;
        if (absDiff < step) {
            m_bodyIsTurning = 0;
            rotStep = deltaAngle;
        } else {
            rotStep = step;
            if (deltaAngle < zero)
                rotStep = -rotStep;
            m_bodyIsTurning = 1;
        }

        if (rotStep != lbl_8027A0F4) {
            radian3 rot = m_rotation.Angles();
            rot.y += rotStep;
            SetRotations(rot);

            if (m_animationMode != 175) {
                PlayAnyModeAnimationFrom(175);
                m_animationMode = 175;
            }
        }
    }

    if (m_animationMode != 26 && m_bodyIsTurning == 0) {
        PlayAnyModeAnimationFrom(26);
        m_animationMode = 26;
    }
}
