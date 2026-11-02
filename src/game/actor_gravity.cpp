#include "game/actor_internal.hpp"

extern "C" {
void __ct__13CBasicPhysicsFv(void* self);
}

void CActor::SetGravityEffect(float gravity)
{
    void** ppPhys = (void**)((char*)this + 0x114);
    if (*ppPhys == 0)
    {
        if (gravity != 1.0f)
        {
            void* mem = allocGameClass(0x40);
            if (mem != 0)
            {
                __ct__13CBasicPhysicsFv(mem);
                *ppPhys = mem;
                *(float*)((char*)mem + 0xC) = gravity;
            }
        }
    }
    else
    {
        *(float*)((char*)(*ppPhys) + 0xC) = gravity;
    }
}
