#include "game/actor_internal.hpp"

// 0x80181688: Airborne claw spin/slice attack initiation
extern "C" void fn_80181688(void* player)
{
    char* p = static_cast<char*>(player);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x20) *= 0.5f;
    }

    *reinterpret_cast<int*>(p + 0x8B0) = 4;
}
