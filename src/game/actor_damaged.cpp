#include "game/actor_internal.hpp"

bool CActor::IsDamagedByKind(int kind) const
{
    const void* pHealth = *(const void**)((const char*)this + 0x200);
    if (pHealth == 0)
        return false;

    unsigned int mask = *(const unsigned int*)((const char*)pHealth + 0x10);
    if (mask == 0)
        return true;

    return (mask & (1U << kind)) != 0;
}
