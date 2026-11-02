extern "C" void fn_80117414(float*, int, float, float, float);
extern "C" void BuildAngles__15CSchizoRotationFRC10quaternion(float*, const void*);

extern "C" void fn_80178900(void* player, float magnitude, float smoothing, float elapsed)
{
    char* p = static_cast<char*>(player);
    float turn = *reinterpret_cast<float*>(p + 0x59C);
    float target = 0.0f;
    if (turn != 0.0f)
    {
        const char* physics = *reinterpret_cast<const char* const*>(p + 0x114);
        float x = 0.0f, y = 0.0f, z = 0.0f;
        if (physics != 0)
        {
            x = *reinterpret_cast<const float*>(physics + 0x1C);
            y = *reinterpret_cast<const float*>(physics + 0x20);
            z = *reinterpret_cast<const float*>(physics + 0x24);
        }
        if (x * x + y * y + z * z != 0.0f)
            target = turn < 0.0f ? -magnitude : magnitude;
    }
    float* roll = reinterpret_cast<float*>(p + 0x824);
    fn_80117414(roll, static_cast<int>(elapsed / 0.01666666753590107f), *roll, target, smoothing);
    *reinterpret_cast<unsigned char*>(p + 0x32) |= 2;
    if (*reinterpret_cast<int*>(p + 0xF4) != 0)
    {
        *reinterpret_cast<int*>(p + 0xF4) = 0;
        float angles[3];
        BuildAngles__15CSchizoRotationFRC10quaternion(angles, p + 0xF8);
        float* saved = reinterpret_cast<float*>(p + 0x108);
        saved[0] = angles[0]; saved[1] = angles[1]; saved[2] = angles[2];
    }
    *reinterpret_cast<float*>(p + 0x110) = *roll * 0.01745329238474369f;
}
