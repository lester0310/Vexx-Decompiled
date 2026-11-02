extern "C" int fn_801A0564(const void* ringObj)
{
    if (ringObj != 0)
    {
        const char* r = static_cast<const char*>(ringObj);
        return *reinterpret_cast<const int*>(r + 0x8C) != 0;
    }
    return 0;
}
