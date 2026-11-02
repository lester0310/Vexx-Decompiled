// 0x80188C9C: Emit elemental particles for active suit aura
extern "C" void fn_80188C9C(void* player, float elapsed)
{
    char* p = static_cast<char*>(player);
    int suit = *reinterpret_cast<int*>(p + 0x8FC);
    if (suit != 0)
    {
        *reinterpret_cast<float*>(p + 0x900) += elapsed;
    }
}
