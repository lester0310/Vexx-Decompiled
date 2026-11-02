extern "C" float fn_80251A60(const void* handler, int action);

// Update the force used by the swimming scale helpers. The names of the
// joystick action and tuning fields remain provisional.
extern "C" float fn_80178A20(void* player)
{
    char* p = static_cast<char*>(player);
    float input = fn_80251A60(p + 0x530, 11);
    float desired = 0.0f;
    if (input > 0.05f)
    {
        float normalized = (input - 0.05f) * 1.0526316165924072f;
        float curve = normalized * normalized * 2.0f;
        if (!(1.0f > curve)) curve = 1.0f;
        int mode = *reinterpret_cast<int*>(p + 0x8AC);
        float maximum = *reinterpret_cast<float*>(p + (mode == 3 ? 0x3D8 : 0x3AC));
        desired = curve * maximum;
    }
    float& force = *reinterpret_cast<float*>(p + 0xCA4);
    float old = force;
    if (desired > old)
    {
        float previous = *reinterpret_cast<float*>(p + 0xCA0);
        force = previous + (desired - previous) * 0.5f;
        float magnitude = force < 0.0f ? -force : force;
        if (magnitude < 0.001f) force = 0.0f;
    }
    else
        force = desired;
    *reinterpret_cast<float*>(p + 0xCA0) = old;
    return force;
}
