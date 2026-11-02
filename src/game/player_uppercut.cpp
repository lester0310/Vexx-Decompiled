#include "game/actor_internal.hpp"

// 0x80182058: Rising claw uppercut attack launch
extern "C" void fn_80182058(void* player, float launchVelocity)
{
    char* p = static_cast<char*>(player);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x20) = launchVelocity;
    }

    *reinterpret_cast<int*>(p + 0x8B0) = 3;
    *reinterpret_cast<unsigned int*>(p + 0xA6C) |= 0x04U;
}
