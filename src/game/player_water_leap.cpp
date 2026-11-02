#include "game/actor_internal.hpp"

// 0x80179238: Dolphin kick leap out of water towards shore
extern "C" void fn_80179238(void* player, float leapPower)
{
    char* p = static_cast<char*>(player);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x20) = leapPower;
    }
    *reinterpret_cast<int*>(p + 0x8AC) = 0;
    *reinterpret_cast<unsigned int*>(p + 0xA6C) = 0x0F;
}
