// 0x801864FC: Electric shock paralysis and stun timer
extern "C" void fn_801864FC(void* player, float shockDuration)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<float*>(p + 0x8E4) = shockDuration;
    *reinterpret_cast<int*>(p + 0x8AC) = 9;
}
