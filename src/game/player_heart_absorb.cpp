extern "C" void fn_80187820(void*, float);

// 0x801885CC: Absorb shadow heart pickup and update heart counter
extern "C" void fn_801885CC(void* player, int heartId)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0x8F8) += 1;
    fn_80187820(player, 4.0f);
}
