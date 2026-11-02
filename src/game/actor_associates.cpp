#include "game/actor_internal.hpp"
#include "game/CActorAssociates.hpp"

extern "C" {
void __16CActorAssociates(void* self);
void destroyAssociates(void* self, int flags) __asm__("_._16CActorAssociates");
}

void CActor::AddAssociates()
{
    void** ppAssoc = (void**)((char*)this + 0x208);
    if (*ppAssoc == 0)
    {
        void* mem = allocGameClass(0x50);
        if (mem != 0)
        {
            __16CActorAssociates(mem);
            void* old = *ppAssoc;
            if (old != 0)
            {
                destroyAssociates(old, 3);
            }
            *ppAssoc = mem;
        }
    }
}
