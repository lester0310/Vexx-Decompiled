// 0x80177EDC: Idle treading water state and bobbing rhythm
extern "C" void fn_80177EDC(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0x8AC) = 1;
    *reinterpret_cast<float*>(p + 0x5C4) = 0.0f;
}
