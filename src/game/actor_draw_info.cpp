#include "game/actor_internal.hpp"

extern "C" {
void* __nw__19CGameClassAllocatorUi(unsigned int size);
void fn_800FE158(void* self);
void fn_800FE1F8(void* self, int flags);
}

void CActor::AddDrawInfo()
{
    void** ppDraw = (void**)((char*)this + 0x1E4);
    if (*ppDraw == 0)
    {
        void* mem = __nw__19CGameClassAllocatorUi(0x10);
        if (mem != 0)
        {
            fn_800FE158(mem);
            void* old = *ppDraw;
            if (old != 0)
            {
                fn_800FE1F8(old, 3);
            }
            *ppDraw = mem;
        }
    }
}
