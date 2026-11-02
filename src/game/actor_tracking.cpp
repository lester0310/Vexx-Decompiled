#include "game/actor_internal.hpp"

void CActor::SetTrackingId(const void* id)
{
    void** ppSpec = (void**)((char*)this + 0x20C);
    if (*ppSpec == 0)
    {
        if (id != 0)
        {
            AddSpecialties();
        }
    }
    void* pSpec = *ppSpec;
    if (pSpec != 0)
    {
        *(const void**)((char*)pSpec + 0x54) = id;
    }
}
