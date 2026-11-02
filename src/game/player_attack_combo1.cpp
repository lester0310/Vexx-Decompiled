// 0x80180020: Primary ground claw attack combo phase 1
extern "C" void fn_80180020(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0x8B0) = 1;
    *reinterpret_cast<float*>(p + 0x8B4) = 0.2f;
    *reinterpret_cast<unsigned int*>(p + 0xA6C) |= 0x01U;
}
