#include "game/level_internal.hpp"

extern "C" {
int fn_80052574(const CLevel* self);
}

/**
 * @brief CLevel::WasJustLoaded (0x800524F0, 132 B)
 *
 * Checks if the level just finished loading, updates state flag, and returns status.
 */
extern "C" int fn_800524F0(CLevel* self)
{
    unsigned char* pBytes = (unsigned char*)self;
    if (pBytes[0x356] != 0)
        return 0;

    int loadState = *(int*)(pBytes + 0x310);
    if (loadState == 0 || loadState == 11 || (loadState == 4 && fn_80052574(self) != 0))
    {
        pBytes[0x356] = 1;
        return 1;
    }

    return 0;
}
