// 0x8018455C: Detach carried object upon taking damage or entering water
extern "C" void fn_8018455C(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<void**>(p + 0x288) = 0;
    *reinterpret_cast<int*>(p + 0x8AC) = 0;
}
