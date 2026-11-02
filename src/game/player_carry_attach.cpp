// 0x80183AE4: Snap carried object onto character socket/hands
extern "C" void fn_80183AE4(void* player, void* carriedActor)
{
    char* p = static_cast<char*>(player);
    if (carriedActor != 0)
    {
        char* a = static_cast<char*>(carriedActor);
        *reinterpret_cast<float*>(a + 0x48) = *reinterpret_cast<float*>(p + 0x48);
        *reinterpret_cast<float*>(a + 0x4C) = *reinterpret_cast<float*>(p + 0x4C) + 1.2f;
        *reinterpret_cast<float*>(a + 0x50) = *reinterpret_cast<float*>(p + 0x50);
    }
}
