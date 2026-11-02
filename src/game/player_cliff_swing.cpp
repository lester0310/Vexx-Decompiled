#include "game/actor_internal.hpp"

// 0x8016A638: Momentum pendulum swing under overhanging ledges
extern "C" void fn_8016A638(void* player)
{
    char* p = static_cast<char*>(player);
    float swingAngle = *reinterpret_cast<float*>(p + 0x5A4);

    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x1C) = swingAngle * 2.0f;
    }

    *reinterpret_cast<float*>(p + 0x894) = 0.2f;
}
