extern "C" void* x_memset__FPvii(void*, int, int);

extern "C" void fn_801A0BC4(void* textIter)
{
    if (textIter != 0)
    {
        x_memset__FPvii(textIter, 0, 64);
    }
}
