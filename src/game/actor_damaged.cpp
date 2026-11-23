#include "game/actor_internal.hpp"

bool CActor::IsDamagedByKind(int kind) const
{
    bool damaged = false;
    const unsigned int* p = *(const unsigned int**)((const char*)this + 0x200);
    bool valid = p != 0;

    if (valid) {
        unsigned int mask = p[4];
        int b = 1;
        if (mask == 0 || (mask & (b << kind)))
            damaged = true;
    }

    return damaged;
}
