extern "C" void BuildAngles__15CSchizoRotationFRC10quaternion(float*, const void*);
extern "C" float x_ModAngle2__Ff(float);
extern "C" void SetRotations__6CActorFRC7radian3(void*, const float*);
extern "C" void fn_80178900(void*, float, float, float);

static void rotation(char* p, float* angles)
{
    if (*reinterpret_cast<int*>(p + 0xF4) != 0)
        BuildAngles__15CSchizoRotationFRC10quaternion(angles, p + 0xF8);
    else
    {
        const float* source = reinterpret_cast<const float*>(p + 0x108);
        angles[0] = source[0]; angles[1] = source[1]; angles[2] = source[2];
    }
}

extern "C" void fn_8016ADB8(void* player, float elapsed)
{
    char* p = static_cast<char*>(player);
    float input = *reinterpret_cast<float*>(p + 0x5A4);
    float delta = 0.0f;
    if (input != 0.0f)
        delta = *reinterpret_cast<float*>(p + 0x4C0) * 0.01745329238474369f * -input * elapsed;
    *reinterpret_cast<float*>(p + 0x59C) = delta;
    float angles[3];
    if (delta != 0.0f)
    {
        rotation(p, angles);
        delta = x_ModAngle2__Ff(delta);
        *reinterpret_cast<float*>(p + 0x59C) = delta;
        angles[1] += delta;
        SetRotations__6CActorFRC7radian3(player, angles);
    }
    rotation(p, angles);
    float pitchDegrees = x_ModAngle2__Ff(angles[0]) * 57.2957763671875f;
    float value = 50.0f;
    if (pitchDegrees > 0.0f)
        value *= 1.0f - pitchDegrees / *reinterpret_cast<float*>(p + 0x4B0);
    fn_80178900(player, value, 0.05f, elapsed);
}
