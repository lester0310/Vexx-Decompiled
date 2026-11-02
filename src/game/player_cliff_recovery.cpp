extern "C" void fn_80168B1C(void*, float, float);
extern "C" void fn_80177EDC(void*);

// 0x80168E9C: Ledge slip recovery and hand re-grip calculation
extern "C" void fn_80168E9C(void* player, float recoveryRate, float elapsed)
{
    char* p = static_cast<char*>(player);
    float slip = *reinterpret_cast<float*>(p + 0x5C4);
    if (slip > 0.0f)
    {
        slip -= recoveryRate * elapsed;
        if (slip < 0.0f)
            slip = 0.0f;
        *reinterpret_cast<float*>(p + 0x5C4) = slip;
    }
    else
    {
        fn_80177EDC(player);
    }
    fn_80168B1C(player, 0.0f, elapsed);
}
