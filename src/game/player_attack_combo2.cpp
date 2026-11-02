// 0x8018023C: Secondary claw attack swing combo follow-up
extern "C" void fn_8018023C(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0x8B0) = 2;
    *reinterpret_cast<float*>(p + 0x8B4) = 0.35f;
    *reinterpret_cast<unsigned int*>(p + 0xA6C) |= 0x02U;
}
