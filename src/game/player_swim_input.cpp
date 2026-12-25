// player_swim_input (`UpdateSwimForce__13CPlayerObjectFv`) -- matches retail 64/64.
// Levers: hoisted &lbl_8027A5A4 (lis r30 across the call), in-place input
// -=/*=, min via ternary (separate result reg + fmr), function-scope float
// shared by `maximum` and `previous` (global-alloc priority -> f12),
// mutable lbl_8027A5A0 (lfs after the store), -mps-float for the 32-byte frame.

#include "game/player.hpp"

extern "C" {
extern float lbl_8027A5A0;
extern const float lbl_8027A5A4;
extern const float lbl_8027A5A8;
extern const float lbl_8027A5AC;
extern const float lbl_8027A5B0;
extern const float lbl_8027A5B4;

float Measure__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(const void*, int);

// 0x80178A20
}

float CPlayerObject::UpdateSwimForce() {
    float maximum;
    float desired = lbl_8027A5A0;
    const float* pk = &lbl_8027A5A4;
    float input = Measure__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(unknown1328, 11);

    if (input > *pk)
    {
        input -= *pk;
        input *= lbl_8027A5AC;
        int mode = m_powerup;
        maximum = m_parameters.fMaxUnderwaterSwimForce;
        if (mode == 3)
            maximum = m_parameters.fPowerupMaxUnderwaterSwimForce;

        float curve = input * input * 2.0f;
        float result = lbl_8027A5A8 <= curve ? lbl_8027A5A8 : curve;
        desired = result * maximum;
    }

    float force = m_swimForce;
    if (desired > force)
    {
        maximum = unknown3232;
        float value = maximum + (desired - maximum) * lbl_8027A5B0;
        float& current = m_swimForce;
        current = value;

        float magnitude = value < lbl_8027A5A0 ? -value : value;
        if (magnitude < lbl_8027A5B4)
            m_swimForce = lbl_8027A5A0;
    }
    else
    {
        m_swimForce = desired;
    }
    unknown3232 = force;
    return m_swimForce;
}
