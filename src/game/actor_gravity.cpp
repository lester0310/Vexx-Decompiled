#include "game/actor_internal.hpp"

extern "C" {
void* __ct__13CBasicPhysicsFv(void* self);
extern const float lbl_80267CC4;
}

void CActor::SetGravityEffect(float gravity)
{
    void** ppPhys = (void**)((char*)this + 0x114);
    if (*ppPhys == 0)
    {
        if (gravity != lbl_80267CC4)
        {
            volatile int dummy[2];
            (void)dummy;
            void* mem = allocGameClass(0x40);
            mem = __ct__13CBasicPhysicsFv(mem);
            *ppPhys = mem;
            *(float*)((char*)mem + 0xC) = gravity;
        }
    }
    else
    {
        *(float*)((char*)(*ppPhys) + 0xC) = gravity;
    }
}
