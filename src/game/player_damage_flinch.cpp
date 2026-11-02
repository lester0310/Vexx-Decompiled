#include "game/actor_internal.hpp"

// 0x80185E04: Damage reaction and flinch recoil physics
extern "C" void fn_80185E04(void* player, float damageAmount, float knockback)
{
    char* p = static_cast<char*>(player);
    float currentHealth = *reinterpret_cast<float*>(p + 0x484);
    currentHealth -= damageAmount;
    if (currentHealth < 0.0f)
        currentHealth = 0.0f;
    *reinterpret_cast<float*>(p + 0x484) = currentHealth;

    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x1C) = -knockback;
        *reinterpret_cast<float*>(phys + 0x20) = 4.0f;
    }

    *reinterpret_cast<float*>(p + 0x894) = 0.5f;
    *reinterpret_cast<int*>(p + 0x8AC) = 8;
}
