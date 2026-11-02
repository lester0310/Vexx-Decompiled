#include "game/level_internal.hpp"

void CLevelFragment::SetActor(CActor* pActor)
{
    *(void**)this = (void*)pActor;
}

extern "C" void LoadActorResources__FP6CActor(CActor* pActor)
{
    (void)pActor;
}
