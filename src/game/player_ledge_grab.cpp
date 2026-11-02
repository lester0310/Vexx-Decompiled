#include "game/actor_internal.hpp"

extern "C" void fn_80168524(void*, unsigned char, unsigned char);
extern "C" void fn_80197A34(void*);

// 0x801690A8: Main ledge grab collision evaluation and grip state entry
extern "C" int fn_801690A8(void* player, void* collisionInfo)
{
    char* p = static_cast<char*>(player);
    if (collisionInfo == 0)
        return 0;

    fn_80197A34(player);
    fn_80168524(player, 1, 1);

    *reinterpret_cast<int*>(p + 0x8A8) = 1;
    *reinterpret_cast<float*>(p + 0x5C4) = 0.0f;

    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x1C) = 0.0f;
        *reinterpret_cast<float*>(phys + 0x20) = 0.0f;
        *reinterpret_cast<float*>(phys + 0x24) = 0.0f;
    }

    return 1;
}
