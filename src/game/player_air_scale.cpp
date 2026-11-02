extern "C" float x_sqrt__Ff(float value);

// The enclosing movement code calls this helper before gliding calculations.
// Mode and field names remain unknown; the constants are from the retail DOL.
extern "C" float fn_8016A860(const void* player)
{
    const char* p = static_cast<const char*>(player);
    const int* modePointer = *reinterpret_cast<const int* const*>(p + 0x144);
    int mode = modePointer != 0 ? *modePointer : 0;
    float scale = *reinterpret_cast<const float*>(p + 0xAFC);

    if (mode == 0x25)
        return 0.0f;
    if (mode == 0x1F || mode == 0x20)
    {
        const char* physics = *reinterpret_cast<const char* const*>(p + 0x114);
        float x = 0.0f;
        float z = 0.0f;
        if (physics != 0)
        {
            x = *reinterpret_cast<const float*>(physics + 0x1C);
            z = *reinterpret_cast<const float*>(physics + 0x24);
        }
        float speed = x_sqrt__Ff(x * x + z * z);
        if (speed > 20.0f)
            speed = 20.0f;
        scale *= (1.0f - speed / 20.0f) * 0.3f + 0.2f;
    }
    return scale;
}

// The caller selects another air-control parameter. Modes 0x1F and 0x20
// apply the speed factor a second time; mode 2 first overrides the base.
extern "C" float fn_8016A95C(const void* player)
{
    const char* p = static_cast<const char*>(player);
    float scale = fn_8016A860(player);
    if (*reinterpret_cast<const int*>(p + 0x8AC) == 2)
        scale = *reinterpret_cast<const float*>(p + 0x4A8);

    const int* mode = *reinterpret_cast<const int* const*>(p + 0x144);
    int current = mode != 0 ? mode[0] : 0;
    if (current == 0x25)
        return 0.7f;
    if (current == 0x1E && mode[1] == 0x25)
        return 0.25f;
    if (current == 0x1F || current == 0x20)
    {
        const char* physics = *reinterpret_cast<const char* const*>(p + 0x114);
        float x = 0.0f;
        float z = 0.0f;
        if (physics != 0)
        {
            x = *reinterpret_cast<const float*>(physics + 0x1C);
            z = *reinterpret_cast<const float*>(physics + 0x24);
        }
        float speed = x_sqrt__Ff(x * x + z * z);
        if (speed > 20.0f)
            speed = 20.0f;
        scale *= (1.0f - speed / 20.0f) * 0.3f + 0.2f;
    }
    return scale;
}
