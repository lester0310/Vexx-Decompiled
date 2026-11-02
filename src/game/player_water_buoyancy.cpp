#include "game/actor_internal.hpp"

// 0x80178534: Calculate vertical buoyant force relative to water depth
extern "C" void fn_80178534(void* player, float depth, float buoyancyFactor)
{
    char* p = static_cast<char*>(player);
    if (depth > 0.0f)
    {
        if (*reinterpret_cast<void**>(p + 0x114) == 0)
            static_cast<CActor*>(player)->AddPhysics();

        char* phys = *reinterpret_cast<char**>(p + 0x114);
        if (phys != 0)
        {
            float upForce = depth * buoyancyFactor;
            *reinterpret_cast<float*>(phys + 0x20) += upForce;
        }
    }
}
