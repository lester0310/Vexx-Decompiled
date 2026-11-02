// 0x80183A28: Lift and pickup object from world floor
extern "C" void fn_80183A28(void* player, void* carriedActor)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<void**>(p + 0x288) = carriedActor;
    *reinterpret_cast<int*>(p + 0x8AC) = 7;
}
