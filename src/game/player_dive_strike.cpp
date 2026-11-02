#include "game/actor_internal.hpp"

// 0x8018228C: Diagonal dive strike attack from airborne position
extern "C" void fn_8018228C(void* player, float forwardImpulse, float downImpulse)
{
    char* p = static_cast<char*>(player);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x1C) = forwardImpulse;
        *reinterpret_cast<float*>(phys + 0x20) = -downImpulse;
    }

    *reinterpret_cast<int*>(p + 0x8B0) = 5;
}
