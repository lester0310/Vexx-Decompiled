// 0x80178FF0: Transition into fully submerged swimming mode
extern "C" void fn_80178FF0(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0x8AC) = 3;
    *reinterpret_cast<float*>(p + 0xAF8) = 1.0f;
}
