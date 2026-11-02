// Explicit destination matches the observed return-by-address convention.
extern "C" void BuildAngles__15CSchizoRotationFRC10quaternion(float*, const void*);
extern "C" float x_ModAngle2__Ff(float);
extern "C" void fn_80117474(float*, int, float, float, float);
extern "C" void SetRotations__6CActorFRC7radian3(void*, const float*);
extern "C" void fn_8016AAAC(void*, float);
extern "C" void fn_8016ADB8(void*, float);

static void readGlideRotation(char* player, float* angles)
{
    if (*reinterpret_cast<int*>(player + 0xF4) != 0)
        BuildAngles__15CSchizoRotationFRC10quaternion(angles, player + 0xF8);
    else
    {
        const float* rotation = reinterpret_cast<const float*>(player + 0x108);
        angles[0] = rotation[0];
        angles[1] = rotation[1];
        angles[2] = rotation[2];
    }
}

extern "C" void fn_8016DF78(void* player, float elapsed)
{
    char* p = static_cast<char*>(player);
    float limit = *reinterpret_cast<float*>(p + 0x4B0);
    float input = *reinterpret_cast<float*>(p + 0x5A8);
    float target = (-limit + (limit - -limit) * ((input + 1.0f) * 0.5f)) * 0.01745329238474369f;
    float angles[3];
    readGlideRotation(p, angles);
    fn_80117474(&angles[0], static_cast<int>(elapsed / 0.01666666753590107f), angles[0], target, 0.05f);
    angles[0] = x_ModAngle2__Ff(angles[0]);
    SetRotations__6CActorFRC7radian3(player, angles);
    fn_8016AAAC(player, elapsed);
    fn_8016ADB8(player, elapsed);
    readGlideRotation(p, angles);
    float degrees = x_ModAngle2__Ff(angles[0]) * 57.2957763671875f;
    float halfLimit = *reinterpret_cast<float*>(p + 0x4B0) * 0.5f;
    int desired = degrees < -halfLimit ? 0x22 : (degrees > halfLimit ? 0x23 : 0x21);
    const int* mode = *reinterpret_cast<const int* const*>(p + 0x144);
    if ((mode != 0 ? *mode : 0) != desired)
    {
        char* table = *reinterpret_cast<char**>(p + 0x260);
        short adjustment = *reinterpret_cast<short*>(table + 0x260);
        typedef void (*ChangeMode)(void*, int);
        ChangeMode changeMode = *reinterpret_cast<ChangeMode*>(table + 0x264);
        changeMode(p + adjustment, desired);
    }
    *reinterpret_cast<float*>(p + 0x8BC) = degrees;
}
