#include "game/actor_internal.hpp"

extern "C" {
void fn_800FE340(void* self);
}

void CActor::AddHealthInfo()
{
    void** ppHealth = (void**)((char*)this + 0x200);
    if (*ppHealth == 0)
    {
        void* mem = allocGameClass(0x1C);
        if (mem != 0)
        {
            fn_800FE340(mem);
            void* old = *ppHealth;
            if (old != 0)
            {
                freeGameClass(old);
            }
            *ppHealth = mem;
        }
    }
}
