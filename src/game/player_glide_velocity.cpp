#include "game/actor_internal.hpp"

extern "C" void ForwardInWorld__6CActorCFv(float*, const void*);
extern "C" void BuildAngles__15CSchizoRotationFRC10quaternion(float*, const void*);
extern "C" void fn_802269B0(void*, const char*, ...);
extern "C" char lbl_80309C0C[];
extern "C" const char lbl_80279FE8[];
extern "C" const char lbl_80279FF4[];

extern "C" void fn_8016AAAC(void* player, float elapsed)
{
    char* p = static_cast<char*>(player);
    float input = *reinterpret_cast<float*>(p + 0x5A8);
    float& speed = *reinterpret_cast<float*>(p + 0x8B8);
    float acceleration = *reinterpret_cast<float*>(p + 0x4B8);
    if (input < 0.0f)
        speed += -input * acceleration * elapsed;
    else if (input > 0.0f)
        speed -= input * acceleration * elapsed;
    else if (speed < 10.0f)
    {
        speed += elapsed;
        if (speed > 10.0f) speed = 10.0f;
    }
    if (speed < 0.0f) speed = 0.0f;
    float maximum = *reinterpret_cast<float*>(p + 0x4B4);
    if (speed > maximum) speed = maximum;
    fn_802269B0(lbl_80309C0C, lbl_80279FE8, 10.0f, 300.0f, speed);

    float forward[3];
    ForwardInWorld__6CActorCFv(forward, player);
    float length = x_sqrt(forward[0] * forward[0] + forward[1] * forward[1] + forward[2] * forward[2]);
    float scale = length > 0.0f ? speed / length : 0.0f;
    float velocity[3] = { forward[0] * scale, forward[1] * scale, forward[2] * scale };
    float angles[3];
    if (*reinterpret_cast<int*>(p + 0xF4) != 0)
        BuildAngles__15CSchizoRotationFRC10quaternion(angles, p + 0xF8);
    else
    {
        const float* rotation = reinterpret_cast<const float*>(p + 0x108);
        angles[0] = rotation[0]; angles[1] = rotation[1]; angles[2] = rotation[2];
    }
    fn_802269B0(lbl_80309C0C, lbl_80279FF4, 10.0f, 320.0f, angles[0]);
    if (*reinterpret_cast<int*>(p + 0xF4) != 0)
        BuildAngles__15CSchizoRotationFRC10quaternion(angles, p + 0xF8);
    else
        angles[0] = *reinterpret_cast<float*>(p + 0x108);
    float verticalLimit = *reinterpret_cast<float*>(p + 0x4BC);
    if (!(angles[0] > 0.0f))
    {
        if (!(verticalLimit > forward[1] * scale)) velocity[1] = verticalLimit;
    }
    else if (!(speed > 0.0f))
    {
        const char* physics = *reinterpret_cast<char**>(p + 0x114);
        float previous = physics != 0 ? *reinterpret_cast<const float*>(physics + 0x20) : 0.0f;
        velocity[1] = !(previous < verticalLimit) ? previous : verticalLimit;
    }
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();
    float* destination = reinterpret_cast<float*>(*reinterpret_cast<char**>(p + 0x114) + 0x1C);
    destination[0] = velocity[0]; destination[1] = velocity[1]; destination[2] = velocity[2];
}
