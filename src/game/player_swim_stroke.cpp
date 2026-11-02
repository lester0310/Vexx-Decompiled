#include "game/actor_internal.hpp"

// 0x801782D8: Apply stroke acceleration impulse during forward swim
extern "C" void fn_801782D8(void* player)
{
    char* p = static_cast<char*>(player);
    float forwardSpeed = *reinterpret_cast<float*>(p + 0x4B4);

    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x1C) += forwardSpeed * 0.5f;
    }
}
