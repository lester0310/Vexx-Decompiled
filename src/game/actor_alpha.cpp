#include "game/actor_internal.hpp"

float CActor::Alpha() const
{
    const void* pDraw = *(const void**)((const char*)this + 0x1E4);
    if (pDraw == 0)
        return 1.0f;
    return *(const float*)((const char*)pDraw + 4);
}
