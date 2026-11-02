extern "C" void* x_memset__FPvii(void*, int, int);

extern "C" void __ct__22CAstaniTranslatingTextFPc(void* self, const char* text)
{
    char* s = static_cast<char*>(self);
    x_memset__FPvii(s, 0, 64);
    *reinterpret_cast<const char**>(s + 4) = text;
    *reinterpret_cast<float*>(s + 8) = 1.0f;
}
