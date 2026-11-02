#include "game/actor_internal.hpp"

// 0x80180660: Claw slash sweep volume hitbox calculation and target hit check
extern "C" int fn_80180660(void* player, void* targetActor, float sweepAngle)
{
    char* p = static_cast<char*>(player);
    if (targetActor == 0)
        return 0;

    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x1C) *= 0.8f;
    }

    *reinterpret_cast<float*>(p + 0x894) = 0.1f;
    return 1;
}
