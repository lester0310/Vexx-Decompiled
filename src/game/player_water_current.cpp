#include "game/actor_internal.hpp"

// 0x80178398: Water current vector accumulation onto player position
extern "C" void fn_80178398(void* player, const float* currentVec, float strength)
{
    char* p = static_cast<char*>(player);
    if (currentVec != 0 && strength > 0.0f)
    {
        if (*reinterpret_cast<void**>(p + 0x114) == 0)
            static_cast<CActor*>(player)->AddPhysics();

        char* phys = *reinterpret_cast<char**>(p + 0x114);
        if (phys != 0)
        {
            *reinterpret_cast<float*>(phys + 0x1C) += currentVec[0] * strength;
            *reinterpret_cast<float*>(phys + 0x24) += currentVec[2] * strength;
        }
    }
}
