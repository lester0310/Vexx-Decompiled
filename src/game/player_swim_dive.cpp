#include "game/actor_internal.hpp"

// 0x80177FFC: Dive downward beneath the water surface
extern "C" void fn_80177FFC(void* player, float diveImpulse)
{
    char* p = static_cast<char*>(player);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x20) = -diveImpulse;
    }
    *reinterpret_cast<int*>(p + 0x8AC) = 2;
}
