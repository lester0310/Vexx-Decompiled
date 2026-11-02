extern "C" float fn_8015A008(const void* textObj, int charIdx)
{
    if (textObj != 0)
    {
        const char* s = static_cast<const char*>(textObj);
        float scale = *reinterpret_cast<const float*>(s + 8);
        return 14.0f * scale;
    }
    return 14.0f;
}
