#include "game/actor_internal.hpp"

extern "C" {
void fn_8012A600(void* self);
}

void CActor::AddFloatingPhysics()
{
    void** ppFloat = (void**)((char*)this + 0x118);
    if (*ppFloat == 0)
    {
        void* mem = allocGameClass(0x1C);
        if (mem != 0)
        {
            fn_8012A600(mem);
            void* old = *ppFloat;
            if (old != 0)
            {
                freeGameClass(old);
            }
            *ppFloat = mem;
        }
    }
}
