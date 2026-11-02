extern "C" void* x_memset__FPvii(void*, int, int);
extern "C" void* __nw__FUi(unsigned int);
extern "C" float x_cos__Ff(float);
extern "C" void* fn_801E94B4(void*, void*, float, float, int, float, int, float, int);

// 0x801683AC: Target search and proximity sensor initialization
extern "C" void fn_801683AC(void* player, void* targetContext)
{
    char* p = static_cast<char*>(player);
    x_memset__FPvii(p + 0x9B4, 0, 12);

    void* mem1 = __nw__FUi(88);
    if (mem1 != 0)
    {
        float c1 = x_cos__Ff(0.5f);
        float c2 = x_cos__Ff(0.7f);
        float c3 = x_cos__Ff(0.8f);
        float c4 = x_cos__Ff(0.9f);
        void* res1 = fn_801E94B4(mem1, targetContext, 1.0f, c1, 7, c2, 1, c3, 4);
        *reinterpret_cast<void**>(p + 0x9B4) = res1;
    }

    void* mem2 = __nw__FUi(88);
    if (mem2 != 0)
    {
        float c1 = x_cos__Ff(0.5f);
        float c2 = x_cos__Ff(0.7f);
        float c3 = x_cos__Ff(0.8f);
        float c4 = x_cos__Ff(0.9f);
        void* res2 = fn_801E94B4(mem2, targetContext, 1.0f, c1, 7, c2, 1, c3, 4);
        *reinterpret_cast<void**>(p + 0x9B8) = res2;
    }
}
