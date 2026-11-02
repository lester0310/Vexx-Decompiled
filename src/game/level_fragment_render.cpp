#include "game/level_internal.hpp"

extern "C" {
void SetRendered__6CActorFi(void* pActor, int bRender);
}

/**
 * @brief CLevelFragment::SetRendered (0x80052744, 228 B)
 *
 * Sets visibility state of level fragment and updates linked actor render state.
 */
void CLevelFragment::SetRendered(int bRender)
{
    *(int*)((char*)this + 0x18) = bRender;
    void* pActor = *(void**)this;
    if (pActor != 0)
    {
        SetRendered__6CActorFi(pActor, bRender);
    }
}
