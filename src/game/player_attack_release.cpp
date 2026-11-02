// 0x80182754: Release attack button and transition to neutral combat stance
extern "C" void fn_80182754(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0x8B0) = 0;
    *reinterpret_cast<unsigned int*>(p + 0xA6C) &= ~0x1FU;
}
