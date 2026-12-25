namespace x_std {
    template<typename T>
    const T& max(const T& a, const T& b);
}

extern "C" {
int InFallingMode__13CPlayerObjectCFv(const void* player)
{
    const char* p = static_cast<const char*>(player);
    const int* mode = *reinterpret_cast<const int* const*>(p + 0x144);
    int value = 0;
    if (mode != 0) {
        value = *mode;
    }
    if (value == 0x1E || value == 0x0B || value == 0x21 ||
        value == 0x22 || value == 0x23 || value == 0x54)
    {
        return 1;
    }
    return 0;
}

void HandleEndOfAnimation__13CPlayerObjectFv(void* player)
{
    *reinterpret_cast<int*>(static_cast<char*>(player) + 0xA34) = 1;
}

float Noise__13CPlayerObjectCFv(const void* player)
{
    return *reinterpret_cast<const float*>(static_cast<const char*>(player) + 0x8A8);
}

void SetNoise__13CPlayerObjectFf(void* player, float noise)
{
    *reinterpret_cast<float*>(static_cast<char*>(player) + 0x8A8) = noise;
}

void addnoise_safe(void* player, float noise)
{
    *reinterpret_cast<float*>(static_cast<char*>(player) + 0x8A8) =
        x_std::max(noise, *reinterpret_cast<float*>(static_cast<char*>(player) + 0x8A8));
}
}
