#include "game/actor_internal.hpp"

// 0x80181ECC: Knockback force calculation applied upon delivering hit
extern "C" void fn_80181ECC(void* player, float knockback)
{
    char* p = static_cast<char*>(player);
    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x1C) -= knockback;
    }
}
