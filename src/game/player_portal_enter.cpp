// 0x80182870: Player entering portal volume boundary
extern "C" void fn_80182870(void* player, void* portal)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<void**>(p + 0x8D0) = portal;
    *reinterpret_cast<float*>(p + 0x8D4) = 1.0f;
}
