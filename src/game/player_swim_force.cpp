// Offsets are from the GameCube player object; the mode and tuning names
// remain provisional. Mode 3 selects the second set of swimming parameters.
extern "C" float SwimForceScale__13CPlayerObjectFv(const void* player)
{
    const char* p = static_cast<const char*>(player);
    int mode = *reinterpret_cast<const int*>(p + 0x8AC);
    float divisor = *reinterpret_cast<const float*>(p + 0x3AC);
    if (mode == 3)
        divisor = *reinterpret_cast<const float*>(p + 0x3D8);
    return *reinterpret_cast<const float*>(p + 0xCA4) / divisor;
}

extern "C" float SwimmingTurnRate__13CPlayerObjectFv(const void* player)
{
    const char* p = static_cast<const char*>(player);
    int mode = *reinterpret_cast<const int*>(p + 0x8AC);
    bool isMode3 = (mode == 3);
    float lower = *reinterpret_cast<const float*>(p + 0x3B4);
    if (isMode3)
        lower = *reinterpret_cast<const float*>(p + 0x3DC);
    float upper = *reinterpret_cast<const float*>(p + 0x3B8);
    if (isMode3)
        upper = *reinterpret_cast<const float*>(p + 0x3E0);
    float diff = upper - lower;
    float divisor = *reinterpret_cast<const float*>(p + 0x3AC);
    if (isMode3)
        divisor = *reinterpret_cast<const float*>(p + 0x3D8);
    float scale = *reinterpret_cast<const float*>(p + 0xCA4) / divisor;
    return lower + scale * diff;
}
