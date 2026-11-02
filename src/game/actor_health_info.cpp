#include "game/actor_internal.hpp"

extern "C" {
void* __nw__19CGameClassAllocatorUi(unsigned int size);
void __dl__19CGameClassAllocatorPv(void* p);
void fn_800FE340(void* self);
}

void CActor::AddHealthInfo()
{
    void** ppHealth = (void**)((char*)this + 0x200);
    if (*ppHealth == 0)
    {
        void* mem = __nw__19CGameClassAllocatorUi(0x1C);
        if (mem != 0)
        {
            fn_800FE340(mem);
            void* old = *ppHealth;
            if (old != 0)
            {
                __dl__19CGameClassAllocatorPv(old);
            }
            *ppHealth = mem;
        }
    }
}
