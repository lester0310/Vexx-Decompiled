extern "C" void fn_80178218(void*);

// 0x80169B70: Climb up onto ledge from hanging position
extern "C" void fn_80169B70(void* player, float progress)
{
    char* p = static_cast<char*>(player);
    fn_80178218(player);

    int grabState = *reinterpret_cast<int*>(p + 0x8AC);
    if (grabState == 2 || grabState == 3)
    {
        *reinterpret_cast<float*>(p + 0x594) = progress;
        *reinterpret_cast<int*>(p + 0x8A8) = 0;
    }
}
