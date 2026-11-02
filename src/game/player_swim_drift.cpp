// 0x80178B20: Passive drift when no swim inputs are active
extern "C" void fn_80178B20(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<float*>(p + 0x59C) = 0.0f;
}
