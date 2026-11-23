#include "game/actor_internal.hpp"

extern "C" {
void AddActor__17CActorRenderGridsFR6CActorRPCv(void* grids, void* actor, void* cell);
void RemoveActor__17CActorRenderGridsFR6CActorRPCv(void* grids, void* actor, void* cell);

void fn_800D6D0C(void* self, float dist)
{
    *(float*)((char*)self + 0x64) = dist;
    if (*(void**)((char*)self + 0x58) != 0)
    {
        int b2 = 0;
        int b1 = 1;
        if ((*(unsigned int*)((char*)self + 0x40) & 0x40) == 0) b1 = 0;
        if (b1) {
            if (*(unsigned char*)((char*)self + 0x2E) != 0) b2 = 1;
        }
        if (b2 != 0) {
            if (*(void**)((char*)self + 0x7C) == 0 && *(void**)((char*)self + 0x80) == 0) {
                void* grids = *(void**)((char*)(*(void**)((char*)self + 0x58)) + 0x24);
                AddActor__17CActorRenderGridsFR6CActorRPCv(grids, self, (char*)self + 0x230);
                return;
            }
        }
    }
    if (*(void**)((char*)self + 0x230) != 0) {
        void* grids = *(void**)((char*)(*(void**)((char*)self + 0x58)) + 0x24);
        RemoveActor__17CActorRenderGridsFR6CActorRPCv(grids, self, (char*)self + 0x230);
    }
}
}
