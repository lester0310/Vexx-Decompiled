#include "game/actor_internal.hpp"

extern "C" {
extern const float lbl_80267CC0;
void* fn_800FE158(void* self);
void fn_800FE1F8(void* self, int flags);
void* __nw__19CGameClassAllocatorUi(unsigned int size);

void fn_800D6AB4(void* self, float alpha)
{
    short pad; (void)&pad;
    void** ppDraw = (void**)((char*)self + 0x1E4);
    void* draw = *ppDraw;
    if (draw == 0)
    {
        if (alpha != lbl_80267CC0)
        {
            void* mem = __nw__19CGameClassAllocatorUi(16);
            void* obj = fn_800FE158(mem);
            void* old = *ppDraw;
            if (old != 0)
            {
                fn_800FE1F8(old, 3);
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
