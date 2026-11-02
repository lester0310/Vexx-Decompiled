extern "C" void fn_801A0594(void* ring, void* actor)
{
    if (ring != 0)
    {
        char* r = static_cast<char*>(ring);
        *reinterpret_cast<int*>(r + 0x8C) = 0;
        *reinterpret_cast<float*>(r + 0x90) = 1.0f;
    }
}
