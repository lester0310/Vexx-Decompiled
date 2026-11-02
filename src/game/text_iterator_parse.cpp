extern "C" int fn_801A0AD8(void* textIter, const char* str)
{
    if (textIter != 0 && str != 0)
    {
        char* t = static_cast<char*>(textIter);
        *reinterpret_cast<const char**>(t + 0x10) = str;
        return 1;
    }
    return 0;
}
