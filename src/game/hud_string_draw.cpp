extern "C" void fn_80159BE0(void* ctx, const char* str, float x, float y, unsigned int color)
{
    if (ctx != 0 && str != 0)
    {
        char* c = static_cast<char*>(ctx);
        *reinterpret_cast<const char**>(c + 0x20) = str;
        *reinterpret_cast<float*>(c + 0x24) = x;
        *reinterpret_cast<float*>(c + 0x28) = y;
        *reinterpret_cast<unsigned int*>(c + 0x2C) = color;
    }
}
