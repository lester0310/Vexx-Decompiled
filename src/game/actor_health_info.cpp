#include "game/actor_internal.hpp"

extern "C" {
void* fn_800FE340(void* self);
}

void CActor::AddHealthInfo()
{
    void** ppHealth = (void**)((char*)this + 0x200);
    if (*ppHealth == 0)
    {
        void* mem = fn_800FE340(allocGameClass(0x1C));
        freeGameClass(*ppHealth);
        *ppHealth = mem;
    }
}
