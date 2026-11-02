#include "game/actor_internal.hpp"
extern "C" void BuildAngles__15CSchizoRotationFRC10quaternion(float*, const void*);
extern "C" float x_ModAngle2__Ff(float);
extern "C" void fn_80197A34(void*);

extern "C" void fn_8016AF80(void* player)
{
    char* p = static_cast<char*>(player);
    float angles[3];
    if (*reinterpret_cast<int*>(p + 0xF4) != 0)
        BuildAngles__15CSchizoRotationFRC10quaternion(angles, p + 0xF8);
    else
        angles[0] = *reinterpret_cast<float*>(p + 0x108);
    float pitch = x_ModAngle2__Ff(angles[0]) * 57.2957763671875f;
    fn_80197A34(player);
    *reinterpret_cast<int*>(p + 0x8AC) = 0;
    int mode;
    if (!(pitch < 0.0f))
        mode = 1;
    else if (pitch < -*reinterpret_cast<float*>(p + 0x4B0) * 0.8f)
        mode = *reinterpret_cast<float*>(p + 0x8B8) > *reinterpret_cast<float*>(p + 0x4B4) * 0.85f ? 0x73 : 0x59;
    else
    {
        const char* physics = *reinterpret_cast<const char* const*>(p + 0x114);
        float x = physics != 0 ? *reinterpret_cast<const float*>(physics + 0x1C) : 0.0f;
        float z = physics != 0 ? *reinterpret_cast<const float*>(physics + 0x24) : 0.0f;
        float speed = x_sqrt(x * x + z * z);
        mode = speed > *reinterpret_cast<float*>(p + 0x4B4) * 0.5f ? 0x59 : 1;
    }
    char* table = *reinterpret_cast<char**>(p + 0x260);
    short adjustment = *reinterpret_cast<short*>(table + 0x260);
    typedef void (*ChangeMode)(void*, int);
    ChangeMode changeMode = *reinterpret_cast<ChangeMode*>(table + 0x264);
    changeMode(p + adjustment, mode);
}
