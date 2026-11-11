#include "game/actor_internal.hpp"

extern "C" {
void* fn_8012A600(void* self);
}

void CActor::AddFloatingPhysics()
{
    void** ppFloat = (void**)((char*)this + 0x118);
    if (*ppFloat == 0)
    {
        void* mem = fn_8012A600(allocGameClass(0x1C));
        freeGameClass(*ppFloat);
        *ppFloat = mem;
    }
}
