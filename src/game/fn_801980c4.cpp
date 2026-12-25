struct Vec3 {
    float x, y, z;
    inline float LengthSquared() const {
        return x * x + y * y + z * z;
    }
};

extern "C" {
extern float lbl_8027CF18;        // non-const -> emits second lfs f0 at 0x44
extern const float lbl_8027CF1C;
extern const float lbl_8027CF20;
extern const float lbl_8031E400;
extern const Vec3 m_ZeroVector__6CActor;

float RunningUphill__13CPlayerObjectCFv(const void* player)
{
    const char* p = (const char*)player;
    float ret = lbl_8027CF18;
    const char* phys = *(const char* const*)(p + 0x114);
    Vec3 vel = phys ? *(const Vec3*)(phys + 0x1C) : m_ZeroVector__6CActor;
    vel.y = lbl_8027CF18;

    if (*(const int*)(p + 0x84C) != 0 && vel.LengthSquared() > lbl_8027CF1C)
    {
        float val = *(const float*)(p + 0x938);
        if (val > lbl_8027CF20)
        {
            ret = val / lbl_8031E400;
        }
    }
    return ret;
}
}
