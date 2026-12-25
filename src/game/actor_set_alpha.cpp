#include "game/actor_internal.hpp"

extern "C" {
extern const float lbl_80267CC0;
void* __ct__14CActorDrawInfoFv(void* self);
void __dt__14CActorDrawInfoFv(void* self, int flags);
void* __nw__19CGameClassAllocatorUi(unsigned int size);

void SetAlpha__6CActorFf(void* self, float alpha)
{
    short pad; (void)&pad;
    void** ppDraw = (void**)((char*)self + 0x1E4);
    void* draw = *ppDraw;
    if (draw == 0)
    {
        if (alpha != lbl_80267CC0)
        {
            void* mem = __nw__19CGameClassAllocatorUi(16);
            void* obj = __ct__14CActorDrawInfoFv(mem);
            void* old = *ppDraw;
            if (old != 0)
            {
                __dt__14CActorDrawInfoFv(old, 3);
            }
            *ppDraw = obj;
            *(float*)((char*)obj + 4) = alpha;
        }
    }
    else
    {
        *(float*)((char*)draw + 4) = alpha;
    }
}
}
