#include "game/level_internal.hpp"

extern "C" {
int ResourcesAreLoaded__6CActorCFv(void* pActor);
}

/**
 * @brief Recursive actor resource check (0x8005299C, 120 B)
 *
 * Verifies that resources are loaded for an actor and all its child entities.
 */
extern "C" int fn_8005299C(void* pActor)
{
    if (pActor == 0)
        return 1;

    if (!ResourcesAreLoaded__6CActorCFv(pActor))
        return 0;

    void* pChild = *(void**)((char*)pActor + 0x84);
    while (pChild != 0)
    {
        if (!fn_8005299C(pChild))
            return 0;
        pChild = *(void**)((char*)pChild + 0x20);
    }

    return 1;
}
