// 0x801815D8: Ground pound ground strike shockwave evaluation
extern "C" void fn_801815D8(void* player, float impactRadius)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<float*>(p + 0x8B8) = impactRadius;
    *reinterpret_cast<float*>(p + 0x894) = 0.4f;
    *reinterpret_cast<int*>(p + 0x8AC) = 0;
}
