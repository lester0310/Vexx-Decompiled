extern "C" void fn_801A0AC0(void* textIter)
{
    if (textIter != 0)
    {
        char* t = static_cast<char*>(textIter);
        *reinterpret_cast<int*>(t + 0x20) = 0;
        *reinterpret_cast<int*>(t + 0x24) = 0;
        *reinterpret_cast<float*>(t + 0x28) = 0.0f;
        *reinterpret_cast<int*>(t + 0x2C) = 0;
    }
}
