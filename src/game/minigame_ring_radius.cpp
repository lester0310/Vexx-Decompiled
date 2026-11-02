extern "C" float fn_801A0528(const void* ringObj)
{
    if (ringObj != 0)
    {
        const char* r = static_cast<const char*>(ringObj);
        return *reinterpret_cast<const float*>(r + 0x88);
    }
    return 0.0f;
}
