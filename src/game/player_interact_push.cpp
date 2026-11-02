#include "game/actor_internal.hpp"

// 0x80184B88: Push against heavy movable stone blocks
extern "C" void fn_80184B88(void* player, void* pushableActor, float pushForce)
{
    char* p = static_cast<char*>(player);
    if (pushableActor != 0 && pushForce > 0.0f)
    {
        *reinterpret_cast<float*>(p + 0x894) = 0.1f;
    }
}
