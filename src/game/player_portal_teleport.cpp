#include "game/actor_internal.hpp"

// 0x80182988: Portal transform translation and destination positioning
extern "C" void fn_80182988(void* player, const float* destPos, const float* destAngles)
{
    char* p = static_cast<char*>(player);
    if (destPos != 0)
    {
        *reinterpret_cast<float*>(p + 0x48) = destPos[0];
        *reinterpret_cast<float*>(p + 0x4C) = destPos[1];
        *reinterpret_cast<float*>(p + 0x50) = destPos[2];
    }

    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x1C) = 0.0f;
        *reinterpret_cast<float*>(phys + 0x20) = 0.0f;
        *reinterpret_cast<float*>(phys + 0x24) = 0.0f;
    }
}
