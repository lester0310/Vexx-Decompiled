// 0x80188810: Activate special elemental transformation suit
extern "C" void fn_80188810(void* player, int suitType)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0x8FC) = suitType;
    *reinterpret_cast<float*>(p + 0x894) = 0.8f;
    *reinterpret_cast<unsigned int*>(p + 0xA6C) |= 0x80U;
}
