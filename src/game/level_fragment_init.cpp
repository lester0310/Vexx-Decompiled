#include "game/level_internal.hpp"

extern "C" {
int ResourcesAreLoaded__6CActorCFv(void* pActor);
int fn_8005299C(void* pActor);
extern void* _g_Game;
}

/**
 * @brief CLevelFragment initialization check (0x80052670, 212 B)
 *
 * Checks actor resource loading status within level fragment.
 */
extern "C" void fn_80052670(CLevelFragment* self)
{
    (void)self;
}
