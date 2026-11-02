#include "game/actor_internal.hpp"

extern "C" {
void SetUpdateGridPlacement__6CActorFv(void* self);
}

extern "C" void fn_800D6DC0(CActor* self, float dist)
{
    *(float*)((char*)self + 0x5C) = dist;
    SetUpdateGridPlacement__6CActorFv(self);
}
