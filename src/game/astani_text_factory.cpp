extern "C" void* __nw__FUi(unsigned int);
extern "C" void __ct__22CAstaniTranslatingTextFPc(void*, const char*);

extern "C" void* Make__22CAstaniTranslatingTextFPCc(const char* text)
{
    void* mem = __nw__FUi(64);
    if (mem != 0)
    {
        __ct__22CAstaniTranslatingTextFPc(mem, text);
    }
    return mem;
}
