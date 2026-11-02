#include "game/actor_internal.hpp"

extern "C" {
void fn_80084360(void* pNode, void* pActor);
}

void CActor::SetNormalDrawDistance(float dist)
{
    *(float*)((char*)this + 0x60) = dist;
    void* pNode = *(void**)((char*)this + 0x58);
    if (pNode != 0)
    {
        unsigned int flags = *(unsigned int*)((char*)this + 0x40);
        unsigned char flag2E = *(unsigned char*)((char*)this + 0x2E);
        if ((flags & 0x40) != 0 && flag2E != 0)
        {
            if (*(void**)((char*)this + 0x7C) == 0 && *(void**)((char*)this + 0x80) == 0)
            {
                fn_80084360(pNode, this);
            }
        }
    }
}
