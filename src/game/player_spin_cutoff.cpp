// 0x80181D9C: Spin attack termination and dizziness state check
extern "C" void fn_80181D9C(void* player)
{
    char* p = static_cast<char*>(player);
    float spinDuration = *reinterpret_cast<float*>(p + 0x8B4);
    if (spinDuration > 3.0f)
    {
        *reinterpret_cast<int*>(p + 0x8AC) = 6;
        *reinterpret_cast<float*>(p + 0x894) = 1.0f;
    }
    *reinterpret_cast<int*>(p + 0x8B0) = 0;
    *reinterpret_cast<float*>(p + 0x8B4) = 0.0f;
}
