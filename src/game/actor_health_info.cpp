#include "game/actor_internal.hpp"

extern "C" {
void* __ct__12CActorHealthFv(void* self);
}

void CActor::AddHealthInfo()
{
    void** ppHealth = (void**)((char*)this + 0x200);
    if (*ppHealth == 0)
    {
        void* mem = __ct__12CActorHealthFv(allocGameClass(0x1C));
        freeGameClass(*ppHealth);
        *ppHealth = mem;
    }
}
