// 0x80183BD8: Update carried object position during player motion
extern "C" void fn_80183BD8(void* player)
{
    char* p = static_cast<char*>(player);
    void* carried = *reinterpret_cast<void**>(p + 0x288);
    if (carried != 0)
    {
        char* a = static_cast<char*>(carried);
        *reinterpret_cast<float*>(a + 0x48) = *reinterpret_cast<float*>(p + 0x48);
        *reinterpret_cast<float*>(a + 0x4C) = *reinterpret_cast<float*>(p + 0x4C) + 1.2f;
        *reinterpret_cast<float*>(a + 0x50) = *reinterpret_cast<float*>(p + 0x50);
    }
}
