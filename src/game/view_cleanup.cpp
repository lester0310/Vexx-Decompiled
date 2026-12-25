#include "game/view.hpp"
extern "C" void* x_memset__FPvii(void*, int, int);
extern "C" void __builtin_delete(void*);

extern "C" void __dt__4viewFv(view* self, s32 flag)
{
    x_memset__FPvii(self, 0, 4);
    if (flag & 1)
        __builtin_delete(self);
}
