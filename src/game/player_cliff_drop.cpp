#include "game/actor_internal.hpp"

extern "C" void fn_80168524(void*, unsigned char, unsigned char);

// 0x80169CA0: Release ledge grip and enter free-fall mode
extern "C" void fn_80169CA0(void* player)
{
    char* p = static_cast<char*>(player);
    fn_80168524(player, 0, 0);

    *reinterpret_cast<int*>(p + 0x8A8) = 0;
    *reinterpret_cast<int*>(p + 0x8AC) = 0;
    *reinterpret_cast<float*>(p + 0x5C4) = 0.0f;

    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x20) = -2.0f;
    }
}
