// 0x80181F74: Maintain combo hit counter and reset timer
extern "C" void fn_80181F74(void* player, int hitCount)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0x8C0) += hitCount;
    *reinterpret_cast<float*>(p + 0x8C4) = 2.0f;
}
