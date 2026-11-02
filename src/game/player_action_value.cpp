// The handler has a 64-byte action-definition array and a parallel 16-byte
// state array. Their broader types and ownership have not yet been recovered.
extern "C" float fn_80251A60(const void* handler, int action)
{
    const char* p = static_cast<const char*>(handler);
    int count = *reinterpret_cast<const int*>(p + 8);
    if (count <= 0) return 0.0f;
    const char* definitions = *reinterpret_cast<const char* const*>(p + 4);
    for (int i = 0; i < count; ++i)
    {
        if (*reinterpret_cast<const int*>(definitions + i * 0x40 + 0x3C) == action)
        {
            const char* states = *reinterpret_cast<const char* const*>(p + 0x18);
            return *reinterpret_cast<const float*>(states + i * 0x10 + 0x0C);
        }
    }
    return 0.0f;
}
