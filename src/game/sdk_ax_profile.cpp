// Vexx (GJXP51) - Dolphin SDK: audio mixer times
// Range: 0x8001A218 - 0x8001A260
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_ax_types.hpp"

extern "C" {
static MixerProfile* profiles;
static u32 profileCount;
static u32 profileIndex;
static u32 profiling;

// 0x8001A218: place for the times of this frame
// Name from the official library, identified by use; not in the PS2 symbols.
MixerProfile* __AXGetCurrentProfile() {
    MixerProfile* profile;
    if (profiling) {
        profile = &profiles[profileIndex];
        profileIndex++;
        profileIndex %= profileCount;
        return profile;
    }
    return 0;
}
}
