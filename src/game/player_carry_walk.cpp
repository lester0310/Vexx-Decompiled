// 0x80184194: Modulate player walking speed while carrying heavy objects
extern "C" float fn_80184194(void* player, float walkSpeed)
{
    char* p = static_cast<char*>(player);
    void* carried = *reinterpret_cast<void**>(p + 0x288);
    if (carried != 0)
    {
        return walkSpeed * 0.75f;
    }
    return walkSpeed;
}
