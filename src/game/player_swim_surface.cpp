#include "game/actor_internal.hpp"

// 0x80177D00: Maintain player surface water alignment and buoyant equilibrium
extern "C" void fn_80177D00(void* player, float surfaceHeight)
{
    char* p = static_cast<char*>(player);
    float currentY = *reinterpret_cast<float*>(p + 0x4C);
    float diff = surfaceHeight - currentY;

    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x20) = diff * 4.0f;
    }
}
