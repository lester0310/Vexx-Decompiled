// 0x80188234: Trigger player death sequence upon health depletion
extern "C" void fn_80188234(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0x8AC) = 10;
    *reinterpret_cast<float*>(p + 0x894) = 2.5f;
}
