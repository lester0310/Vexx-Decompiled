#include "game/actor_internal.hpp"

extern "C" {
void* __nw__19CGameClassAllocatorUi(unsigned int size);
void __dl__19CGameClassAllocatorPv(void* p);
void fn_8012A600(void* self);
}

void CActor::AddFloatingPhysics()
{
    void** ppFloat = (void**)((char*)this + 0x118);
    if (*ppFloat == 0)
    {
        void* mem = __nw__19CGameClassAllocatorUi(0x1C);
        if (mem != 0)
        {
            fn_8012A600(mem);
            void* old = *ppFloat;
            if (old != 0)
            {
                __dl__19CGameClassAllocatorPv(old);
            }
            *ppFloat = mem;
        }
    }
}
