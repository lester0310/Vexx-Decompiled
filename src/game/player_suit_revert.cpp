// 0x80188AF4: Revert transformation suit back to standard form
extern "C" void fn_80188AF4(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0x8FC) = 0;
    *reinterpret_cast<unsigned int*>(p + 0xA6C) &= ~0x80U;
}
