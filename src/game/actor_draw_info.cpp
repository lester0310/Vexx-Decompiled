#include "game/actor_internal.hpp"

extern "C" {
void* fn_800FE158(void* self);
void fn_800FE1F8(void* self, int flags);
}

void CActor::AddDrawInfo()
{
    void** ppDraw = (void**)((char*)this + 0x1E4);
    if (*ppDraw == 0)
    {
        void* mem = fn_800FE158(allocGameClass(0x10));
        void* old = *ppDraw;
        if (old != 0)
        {
            fn_800FE1F8(old, 3);
        }
        *ppDraw = mem;
    }
}
