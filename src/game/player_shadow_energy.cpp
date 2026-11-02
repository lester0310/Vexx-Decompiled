// 0x80188468: Shadow wraith energy accumulation in shadow jar
extern "C" void fn_80188468(void* player, float energyGain)
{
    char* p = static_cast<char*>(player);
    float shadow = *reinterpret_cast<float*>(p + 0x8F4);
    shadow += energyGain;
    if (shadow > 100.0f)
        shadow = 100.0f;
    *reinterpret_cast<float*>(p + 0x8F4) = shadow;
}
