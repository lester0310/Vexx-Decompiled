#include "game/actor_internal.hpp"

// 0x80178E00: Water burst dash / speed kick
extern "C" void fn_80178E00(void* player, float boostPower)
{
    char* p = static_cast<char*>(player);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x1C) += boostPower;
        *reinterpret_cast<float*>(phys + 0x24) += boostPower;
    }
    *reinterpret_cast<float*>(p + 0x894) = 0.3f;
}
