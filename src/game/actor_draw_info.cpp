#include "game/actor_internal.hpp"

extern "C" {
void* __ct__14CActorDrawInfoFv(void* self);
void __dt__14CActorDrawInfoFv(void* self, int flags);
}

void CActor::AddDrawInfo()
{
    void** ppDraw = (void**)((char*)this + 0x1E4);
    if (*ppDraw == 0)
    {
        void* mem = __ct__14CActorDrawInfoFv(allocGameClass(0x10));
        void* old = *ppDraw;
        if (old != 0)
        {
            __dt__14CActorDrawInfoFv(old, 3);
        }
        *ppDraw = mem;
    }
}
