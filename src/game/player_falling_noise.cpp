// InFallingMode: a missing mode object is treated as mode zero.
extern "C" int fn_80197218(const void* player)
{
    const char* p = static_cast<const char*>(player);
    const int* mode = *reinterpret_cast<const int* const*>(p + 0x144);
    int value = mode != 0 ? *mode : 0;
    return value == 0x1E || value == 0x0B || value == 0x21 ||
           value == 0x22 || value == 0x23 || value == 0x54;
}

extern "C" void fn_8019726C(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0xA34) = 1;
}

extern "C" float fn_80197278(const void* player)
{
    const char* p = static_cast<const char*>(player);
    return *reinterpret_cast<const float*>(p + 0x8A8);
}

extern "C" void fn_80197280(void* player, float noise)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<float*>(p + 0x8A8) = noise;
}

// AddNoise selects the greater of the incoming and existing values. The
// incoming value wins on equality or an unordered floating-point comparison.
extern "C" void fn_80197288(void* player, float noise)
{
    char* p = static_cast<char*>(player);
    float* current = reinterpret_cast<float*>(p + 0x8A8);
    if (*current > noise)
        noise = *current;
    *current = noise;
}
