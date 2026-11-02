#include "game/actor_internal.hpp"

// 0x80178C30: Paddle stroke limb animation phase and propulsion
extern "C" void fn_80178C30(void* player, float paddlePhase)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<float*>(p + 0x8B4) = paddlePhase;

    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x1C) *= 1.05f;
        *reinterpret_cast<float*>(phys + 0x24) *= 1.05f;
    }
}
