
// NoHeightTuningOnJump clears bit 1 of the player flags at 0xA6C.
extern "C" void fn_80196F7C(void* player)
{
    char* p = static_cast<char*>(player);
    unsigned int* flags = reinterpret_cast<unsigned int*>(p + 0xA6C);
    *flags &= ~2U;
}
