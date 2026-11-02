#include "game/actor_internal.hpp"

extern "C" {
void* __nw__19CGameClassAllocatorUi(unsigned int size);
void __ct__17CActorSpecialtiesFv(void* self);
void __dt__17CActorSpecialtiesFv(void* self, int flags);
}

void CActor::AddSpecialties()
{
    void** ppSpec = (void**)((char*)this + 0x20C);
    if (*ppSpec == 0)
    {
        void* mem = __nw__19CGameClassAllocatorUi(0x58);
        if (mem != 0)
        {
            __ct__17CActorSpecialtiesFv(mem);
            void* old = *ppSpec;
            if (old != 0)
            {
                __dt__17CActorSpecialtiesFv(old, 3);
            }
            *ppSpec = mem;
        }
    }
}
