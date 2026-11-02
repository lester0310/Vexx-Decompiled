#include "game/actor_internal.hpp"

// 0x801867B0: Environmental hazard contact (lava, acid, spikes)
extern "C" void fn_801867B0(void* player, int hazardType, float damage)
{
    char* p = static_cast<char*>(player);
    float health = *reinterpret_cast<float*>(p + 0x484);
    health -= damage;
    if (health < 0.0f)
        health = 0.0f;
    *reinterpret_cast<float*>(p + 0x484) = health;

    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x20) = 8.0f;
    }

    *reinterpret_cast<float*>(p + 0x894) = 1.0f;
}
