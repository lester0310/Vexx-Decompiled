#include "game/actor_internal.hpp"

extern "C" {
void* __ct__16CFloatingPhysicsFv(void* self);
}

void CActor::AddFloatingPhysics()
{
    void** ppFloat = (void**)((char*)this + 0x118);
    if (*ppFloat == 0)
    {
        void* mem = __ct__16CFloatingPhysicsFv(allocGameClass(0x1C));
        freeGameClass(*ppFloat);
        *ppFloat = mem;
    }
}
