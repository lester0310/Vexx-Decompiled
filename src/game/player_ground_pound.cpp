#include "game/actor_internal.hpp"

// 0x80180F88: Aerial ground pound stall, downward dive acceleration
extern "C" void fn_80180F88(void* player, float diveAcceleration)
{
    char* p = static_cast<char*>(player);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x20) = -diveAcceleration;
        *reinterpret_cast<float*>(phys + 0x1C) = 0.0f;
        *reinterpret_cast<float*>(phys + 0x24) = 0.0f;
    }

    *reinterpret_cast<int*>(p + 0x8AC) = 5;
    *reinterpret_cast<unsigned int*>(p + 0xA6C) |= 0x10U;
}
