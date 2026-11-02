extern "C" void fn_80159BB4(void* glyph, float x, float y)
{
    if (glyph != 0)
    {
        char* g = static_cast<char*>(glyph);
        *reinterpret_cast<float*>(g + 0x10) = x;
        *reinterpret_cast<float*>(g + 0x14) = y;
    }
}
