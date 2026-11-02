
// Offsets are from the GameCube player object; the mode and tuning names
// remain provisional. Mode 3 selects the second set of swimming parameters.
extern "C" float fn_80196C08(const void* player)
{
    const char* p = static_cast<const char*>(player);
    int mode = *reinterpret_cast<const int*>(p + 0x8AC);
    float divisor = *reinterpret_cast<const float*>(p + (mode == 3 ? 0x3D8 : 0x3AC));
    return *reinterpret_cast<const float*>(p + 0xCA4) / divisor;
}

extern "C" float fn_80196C28(const void* player)
{
    const char* p = static_cast<const char*>(player);
    int mode = *reinterpret_cast<const int*>(p + 0x8AC);
    float lower = *reinterpret_cast<const float*>(p + (mode == 3 ? 0x3DC : 0x3B4));
    float upper = *reinterpret_cast<const float*>(p + (mode == 3 ? 0x3E0 : 0x3B8));
    float divisor = *reinterpret_cast<const float*>(p + (mode == 3 ? 0x3D8 : 0x3AC));
    float scale = *reinterpret_cast<const float*>(p + 0xCA4) / divisor;
    return lower + scale * (upper - lower);
}
