#include "game/actor_internal.hpp"
#include "game/CActorAssociates.hpp"

extern "C" {
void* __nw__19CGameClassAllocatorUi(unsigned int size);
void __16CActorAssociates(void* self);
void _._16CActorAssociates(void* self, int flags);
}

void CActor::AddAssociates()
{
    void** ppAssoc = (void**)((char*)this + 0x208);
    if (*ppAssoc == 0)
    {
        void* mem = __nw__19CGameClassAllocatorUi(0x50);
        if (mem != 0)
        {
            __16CActorAssociates(mem);
            void* old = *ppAssoc;
            if (old != 0)
            {
                _._16CActorAssociates(old, 3);
            }
            *ppAssoc = mem;
        }
    }
}
