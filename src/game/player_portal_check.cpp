// 0x8018338C: Check if player has clearance to activate portal
extern "C" int fn_8018338C(void* player)
{
    char* p = static_cast<char*>(player);
    void* portal = *reinterpret_cast<void**>(p + 0x8D0);
    return portal != 0 && *reinterpret_cast<float*>(p + 0x8D4) <= 0.0f;
}
