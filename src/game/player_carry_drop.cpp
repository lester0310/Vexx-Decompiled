// 0x8018409C: Drop carried object gently in place
extern "C" void fn_8018409C(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<void**>(p + 0x288) = 0;
    *reinterpret_cast<int*>(p + 0x8AC) = 0;
}
