extern "C" void FloatBlend__FffRffi(float*, int, float, float, float);
extern "C" void BuildAngles__15CSchizoRotationFRC10quaternion(float*, const void*);
extern "C" const float lbl_8027A598;
extern "C" const float lbl_8026D6B8;
extern "C" const float lbl_8027A59C;
extern "C" const float m_ZeroVector__6CActor[];

struct Vec3f
{
    float x, y, z;
};

extern "C" void Bank__13CPlayerObjectFfff(void* player, float magnitude, float smoothing, float elapsed)
{
    char* p = static_cast<char*>(player);
    float target = lbl_8027A598;
    if (*reinterpret_cast<float*>(p + 0x59C) != lbl_8027A598)
    {
        const char* physics = *reinterpret_cast<const char* const*>(p + 0x114);
        const Vec3f* v = physics != 0
            ? reinterpret_cast<const Vec3f*>(physics + 0x1C)
            : reinterpret_cast<const Vec3f*>(m_ZeroVector__6CActor);
        if (v->x * v->x + v->y * v->y + v->z * v->z != lbl_8027A598)
            target = *reinterpret_cast<float*>(p + 0x59C) < lbl_8027A598
                ? -magnitude : magnitude;
    }
    float* roll = reinterpret_cast<float*>(p + 0x824);
    float* saved = reinterpret_cast<float*>(p + 0x108);
    FloatBlend__FffRffi(roll, static_cast<int>(elapsed / lbl_8026D6B8),
                *roll, target, smoothing);
    *reinterpret_cast<unsigned char*>(p + 0x32) |= 2;
    if (*reinterpret_cast<int*>(p + 0xF4) != 0)
    {
        *reinterpret_cast<int*>(p + 0xF4) = 0;
        float angles[3];
        BuildAngles__15CSchizoRotationFRC10quaternion(angles, p + 0xF8);
        int* dst = reinterpret_cast<int*>(saved);
        dst[0] = *reinterpret_cast<int*>(&angles[0]);
        dst[1] = *reinterpret_cast<int*>(&angles[1]);
        dst[2] = *reinterpret_cast<int*>(&angles[2]);
    }
    saved[2] = *roll * lbl_8027A59C;
}
