#include "game/actor_internal.hpp"

// 0x8018348C: HandlePortalCrossed__13CPlayerObjectFP7CPortalP6CActor
extern "C" void HandlePortalCrossed__13CPlayerObjectFP7CPortalP6CActor(void* player, void* portal, void* actor)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<void**>(p + 0x8D0) = portal;

    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x1C) = 0.0f;
        *reinterpret_cast<float*>(phys + 0x24) = 0.0f;
    }

    *reinterpret_cast<float*>(p + 0x894) = 0.2f;
}
