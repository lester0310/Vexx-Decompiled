// NONMATCHING: 64/68 instructions (+16 bytes)
// BLOCKER: bool-idiom
// NOTES: ### actor_damaged (fn_800D6BA4, retail 68 B / 17 insns)

#include "game/actor_internal.hpp"

bool CActor::IsDamagedByKind(int kind) const
{
    const void* pHealth = *(const void**)((const char*)this + 0x200);
    bool valid = pHealth != 0;
    bool damaged = false;

    if (valid) {
        unsigned int mask = *(const unsigned int*)((const char*)pHealth + 0x10);
        if (mask == 0 || (mask & (1U << kind)) != 0)
            damaged = true;
    }

    return damaged;
}
