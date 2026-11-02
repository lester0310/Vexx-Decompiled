extern "C" void fn_80178158(void* player, float impactSpeed)
{
    char* p = static_cast<char*>(player);
    if (impactSpeed > 10.0f)
    {
        *reinterpret_cast<float*>(p + 0x894) = 0.25f;
    }
}
