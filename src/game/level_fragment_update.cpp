#include "game/level_internal.hpp"

extern "C" {
void SetNeverUpdates__6CActorFi(void* pActor, int bNever);
}

/**
 * @brief CLevelFragment::SetUpdated (0x80052828, 232 B)
 *
 * Sets update state of level fragment and enables/disables actor ticking.
 */
void CLevelFragment::SetUpdated(int bUpdate)
{
    *(int*)((char*)this + 0x14) = bUpdate;
    void* pActor = *(void**)this;
    if (pActor != 0)
    {
        SetNeverUpdates__6CActorFi(pActor, (bUpdate != 0) ? 0 : 1);
    }
}
