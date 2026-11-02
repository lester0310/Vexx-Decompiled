// 0x80180E90: Post-attack cooldown and stance recovery
extern "C" void fn_80180E90(void* player, float elapsed)
{
    char* p = static_cast<char*>(player);
    float recoveryTime = *reinterpret_cast<float*>(p + 0x8B4);
    if (recoveryTime > 0.0f)
    {
        recoveryTime -= elapsed;
        if (recoveryTime <= 0.0f)
        {
            recoveryTime = 0.0f;
            *reinterpret_cast<int*>(p + 0x8B0) = 0;
        }
        *reinterpret_cast<float*>(p + 0x8B4) = recoveryTime;
    }
}
