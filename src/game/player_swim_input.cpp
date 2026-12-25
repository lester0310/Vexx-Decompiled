// player_swim_input (`UpdateSwimForce__13CPlayerObjectFv`) -- matches retail 64/64.
// Levers: hoisted &lbl_8027A5A4 (lis r30 across the call), in-place input
// -=/*=, min via ternary (separate result reg + fmr), function-scope float
// shared by `maximum` and `previous` (global-alloc priority -> f12),
// mutable lbl_8027A5A0 (lfs after the store), -mps-float for the 32-byte frame.

extern "C" {
extern float lbl_8027A5A0;
extern const float lbl_8027A5A4;
extern const float lbl_8027A5A8;
extern const float lbl_8027A5AC;
extern const float lbl_8027A5B0;
extern const float lbl_8027A5B4;

float Measure__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(const void*, int);

// 0x80178A20
float UpdateSwimForce__13CPlayerObjectFv(void* player)
{
    char* p = static_cast<char*>(player);
    float maximum;
    float desired = lbl_8027A5A0;
    const float* pk = &lbl_8027A5A4;
    float input = Measure__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(p + 0x530, 11);

    if (input > *pk)
    {
        input -= *pk;
        input *= lbl_8027A5AC;
        int mode = *reinterpret_cast<int*>(p + 0x8AC);
        maximum = *reinterpret_cast<float*>(p + 0x3AC);
        if (mode == 3)
            maximum = *reinterpret_cast<float*>(p + 0x3D8);

        float curve = input * input * 2.0f;
        float result = lbl_8027A5A8 <= curve ? lbl_8027A5A8 : curve;
        desired = result * maximum;
    }

    float force = *reinterpret_cast<float*>(p + 0xCA4);
    if (desired > force)
    {
        maximum = *reinterpret_cast<float*>(p + 0xCA0);
        float value = maximum + (desired - maximum) * lbl_8027A5B0;
        *reinterpret_cast<float*>(p + 0xCA4) = value;

        float magnitude = value < lbl_8027A5A0 ? -value : value;
        if (magnitude < lbl_8027A5B4)
            *reinterpret_cast<float*>(p + 0xCA4) = lbl_8027A5A0;
    }
    else
    {
        *reinterpret_cast<float*>(p + 0xCA4) = desired;
    }
    *reinterpret_cast<float*>(p + 0xCA0) = force;
    return *reinterpret_cast<float*>(p + 0xCA4);
}
}
