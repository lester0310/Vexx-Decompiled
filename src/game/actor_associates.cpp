#include "game/actor_internal.hpp"
#include "game/CActorAssociates.hpp"

void CActor::AddAssociates()
{
    CActorAssociates** ppAssoc = (CActorAssociates**)((char*)this + 0x208);
    if (*ppAssoc == 0)
    {
        CActorAssociates* mem = new CActorAssociates();
        delete *ppAssoc;
        *ppAssoc = mem;
    }
}
