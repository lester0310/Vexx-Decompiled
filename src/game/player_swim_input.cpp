// NONMATCHING: 252/256 instructions (+16 bytes)
// BLOCKER: bool-idiom
// NOTES: ## player_swim_input (`fn_80178A20`)

extern "C" {
extern const float lbl_8027A5A0;
extern const float lbl_8027A5A4;
extern const float lbl_8027A5A8;
extern const float lbl_8027A5AC;
extern const float lbl_8027A5B0;
extern const float lbl_8027A5B4;

float fn_80251A60(const void*, int);

// 0x80178A20
float fn_80178A20(void* player)
{
    char* p = static_cast<char*>(player);
    float desired = lbl_8027A5A0;
    float input = fn_80251A60(p + 0x530, 11);

    if (input > lbl_8027A5A4)
    {
        float normalized = (input - lbl_8027A5A4) * lbl_8027A5AC;
        int mode = *reinterpret_cast<int*>(p + 0x8AC);
        float maximum = *reinterpret_cast<float*>(p + 0x3AC);
        if (mode == 3)
            maximum = *reinterpret_cast<float*>(p + 0x3D8);

        float curve = normalized * normalized * 2.0f;
        if (lbl_8027A5A8 <= curve)
            curve = lbl_8027A5A8;
        desired = curve * maximum;
    }

    float force = *reinterpret_cast<float*>(p + 0xCA4);
    if (desired > force)
    {
        float previous = *reinterpret_cast<float*>(p + 0xCA0);
        float value = previous + (desired - previous) * lbl_8027A5B0;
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
